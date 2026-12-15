const express = require('express'),
  { rateLimit } = require('express-rate-limit'),
  helmet = require('helmet')
const bcrypt = require('bcryptjs'),
  jwt = require('jsonwebtoken'),
  crypto = require('node:crypto'),
  { z } = require('zod'),
  path = require('node:path')
const { transaction, migrate, pool } = require('./db')
const app = express(),
  api = express.Router(),
  secret = process.env.JWT_ACCESS_SECRET
const hash = (v) => crypto.createHash('sha256').update(v).digest('hex')
function check(ok, message = 'Invalid request', status = 400) {
  if (!ok) throw Object.assign(Error(message), { status, public: true })
}
const password = z
  .string()
  .min(8)
  .max(64)
  .refine((p) => Buffer.byteLength(p) <= 72)
const name = z.string().regex(/^[A-Za-z0-9_]{3,20}$/)
app.use(helmet(), express.json({ limit: '8kb' }))
app.get('/favicon.ico', (req, res) => res.sendStatus(204))
app.use('/api/v1', api)
app.use(
  '/play',
  helmet.contentSecurityPolicy({
    directives: { scriptSrc: ["'self'", "'wasm-unsafe-eval'"] },
  }),
  express.static(path.join(__dirname, '../build/web')),
)
app.use(express.static(path.join(__dirname, '../admin-dashboard')))
app.use(
  '/bootstrap',
  express.static(path.join(__dirname, 'node_modules/bootstrap/dist/css')),
)
app.use(
  '/chart',
  express.static(path.join(__dirname, 'node_modules/chart.js/dist')),
)
api.get('/health', (r, s) => s.json({ data: { alive: true } }))
api.get('/ready', async (r, s) => {
  try {
    await pool.query('SELECT id FROM heroes LIMIT 1')
    s.json({ data: { ready: true } })
  } catch {
    s.status(503).json({ data: { ready: false } })
  }
})
api.use('/auth', rateLimit({ windowMs: 60000, limit: 40 }))
api.use(rateLimit({ windowMs: 60000, limit: 1200 }))
async function session(q, u) {
  const refresh = crypto.randomBytes(32).toString('hex'),
    sid = hash(refresh)
  await q('INSERT INTO sessions VALUES(?,?,DATE_ADD(NOW(),INTERVAL 7 DAY))', [
    sid,
    u.id,
  ])
  return {
    access: jwt.sign({ id: u.id, sid }, secret, { expiresIn: '15m' }),
    refresh,
    username: u.username,
    admin: u.admin,
  }
}
function route(method, url, fn, open = false) {
  api[method](url, async (req, res) => {
    const data = await transaction(async (q) => {
      let u, nonce, fingerprint
      if (!open) {
        let token
        try {
          token = jwt.verify(req.get('authorization')?.slice(7), secret)
        } catch {
          check(false, 'Sign in again', 401)
        }
        ;[u] = await q(
          'SELECT * FROM users WHERE id=? AND locked=0 FOR UPDATE',
          [token.id],
        )
        check(
          u &&
            (
              await q(
                'SELECT token FROM sessions WHERE token=? AND user_id=? AND expires>NOW()',
                [token.sid, u.id],
              )
            ).length,
          'Session closed',
          401,
        )
        u.sid = token.sid
        if (url.startsWith('/admin')) check(u.admin, 'Admin only', 403)
        nonce = req.get('Idempotency-Key')
        if (nonce) {
          check(
            !url.startsWith('/auth/') && !url.startsWith('/admin'),
            'Idempotency only for game actions',
          )
          z.string()
            .regex(/^[a-zA-Z0-9-]{1,64}$/)
            .parse(nonce)
          fingerprint = hash(req.method + req.path + JSON.stringify(req.body))
          const [old] = await q(
            'SELECT * FROM receipts WHERE actor=? AND nonce=?',
            [u.id, nonce],
          )
          if (old) {
            check(old.fingerprint === fingerprint, 'Duplicate key', 409)
            return JSON.parse(old.result)
          }
        }
      }
      const result = await fn(q, req.body || {}, u, req)
      if (nonce)
        await q('INSERT INTO receipts VALUES(?,?,?,?)', [
          u.id,
          nonce,
          fingerprint,
          JSON.stringify(result),
        ])
      return result
    })
    res.json({ data })
  })
}
route(
  'post',
  '/auth/register',
  async (q, b) => {
    const v = z
      .object({
        username: name,
        email: z.email().max(160),
        password,
        confirm: z.string(),
      })
      .parse(b)
    check(v.password === v.confirm, 'Passwords differ')
    await q('INSERT INTO users(username,email,passhash) VALUES(?,?,?)', [
      v.username,
      v.email,
      await bcrypt.hash(v.password, 10),
    ])
    return { registered: true }
  },
  true,
)
route(
  'post',
  '/auth/login',
  async (q, b) => {
    const v = z.object({ identifier: z.string().max(160), password }).parse(b)
    const [u] = await q(
      'SELECT * FROM users WHERE username=? OR email=? FOR UPDATE',
      [v.identifier, v.identifier],
    )
    check(
      u && !u.locked && (await bcrypt.compare(v.password, u.passhash)),
      'Invalid login or locked',
      401,
    )
    await q('UPDATE users SET last_login=NOW() WHERE id=?', [u.id])
    return session(q, u)
  },
  true,
)
route(
  'post',
  '/auth/refresh',
  async (q, b) => {
    const sid = hash(z.string().length(64).parse(b.refresh))
    const [u] = await q(
      'SELECT users.* FROM users JOIN sessions ON users.id=user_id WHERE token=? AND expires>NOW() AND locked=0 FOR UPDATE',
      [sid],
    )
    check(u, 'Sign in again', 401)
    await q('DELETE FROM sessions WHERE token=?', [sid])
    return session(q, u)
  },
  true,
)
route('get', '/auth/me', (q, b, u) => ({
  username: u.username,
  email: u.email,
  admin: u.admin,
}))
route('post', '/auth/logout', async (q, b, u) => {
  await q('DELETE FROM sessions WHERE token=?', [u.sid])
  return { ok: true }
})
route('post', '/auth/change-password', async (q, b, u) => {
  check(
    await bcrypt.compare(password.parse(b.current), u.passhash),
    'Wrong password',
  )
  await q('UPDATE users SET passhash=? WHERE id=?', [
    await bcrypt.hash(password.parse(b.password), 10),
    u.id,
  ])
  await q('DELETE FROM sessions WHERE user_id=?', [u.id])
  return { ok: true }
})
const list = (q, b, u) =>
  q(
    'SELECT id,name,lvl,zone,role_name FROM heroes JOIN profiles ON hero=id WHERE owner=? ORDER BY id',
    [u.id],
  )
route('get', '/characters', list)
route('post', '/characters', async (q, b, u) => {
  check((await list(q, b, u)).length < 3, 'Three heroes maximum')
  const role = b.class ?? 'Archer'
  check(
    require('../game-client/world.json').classes.some((c) => c[0] === role),
    'Unknown class',
  )
  const h = await q('INSERT INTO heroes(owner,name,hp) VALUES(?,?,?)', [
    u.id,
    name.parse(b.name),
    require('./loadout').maxHp({role_name:role,lvl:1}),
  ])
  await q('INSERT INTO profiles(hero,role_name) VALUES(?,?)', [
    h.insertId,
    role,
  ])
  await q('INSERT INTO bag VALUES(?,0,1,3),(?,1,2,2)', [h.insertId, h.insertId])
  return list(q, b, u)
})
route('delete', '/characters/:id', async (q, b, u, r) => {
  check(
    (
      await q('DELETE FROM heroes WHERE id=? AND owner=? AND name=?', [
        +r.params.id,
        u.id,
        name.parse(b.confirm),
      ])
    ).affectedRows,
    'Check hero name',
  )
  return list(q, b, u)
})
require('./game')(route, check)
require('./admin')(route, check)
app.use((err, req, res, next) => {
  const status =
    err instanceof z.ZodError
      ? 400
      : err.code === 'ER_DUP_ENTRY'
        ? 409
        : err.status || 500
  const requestId = crypto.randomUUID()
  if (status >= 500)
    console.error(
      requestId,
      err.code || err.name,
      err.stack
        .split('\n')
        .find((x) => x.includes('backend') && !x.includes('node_modules')),
    )
  res
    .status(status)
    .json({
      error: {
        code: 'HTTP_' + status,
        message: err.public
          ? err.message
          : status === 409
            ? 'Already exists'
            : status === 400
              ? 'Check fields (name 3-20, password 8-64)'
              : 'Service error',
      },
      requestId,
    })
})
async function start() {
  await migrate()
  return app.listen(+process.env.PORT || 3781, '127.0.0.1', () =>
    console.log('PixelQuest ready'),
  )
}
module.exports = { start, app }
if (require.main === module) start()
