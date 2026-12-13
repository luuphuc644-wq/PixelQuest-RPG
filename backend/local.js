// Dedicated local database. The XAMPP user database is never opened.
const { spawn, execFileSync } = require('node:child_process')
const fs = require('node:fs'),
  path = require('node:path'),
  crypto = require('node:crypto')
const env = process.env,
  test = env.PQ_TEST === '1'
const oracle = env.PQ_DB === 'mysql'
const name = oracle ? 'PixelQuestMySQL84' : 'PixelQuestDB'
const dir = test
  ? path.join(require('node:os').tmpdir(), name + '-' + crypto.randomUUID())
  : path.join(env.LOCALAPPDATA, name)
const config = dir + '.json'
const random = () => crypto.randomBytes(32).toString('hex')
const base = oracle
  ? path.resolve(__dirname, '../.deps/mysql-8.4.5-winx64')
  : path.dirname(
      env.MARIADB_BIN || path.join(env.SystemDrive + '/', 'xampp/mysql/bin'),
    )
const exe = path.join(base, 'bin/mysqld.exe')
const options = ['--no-defaults', '--basedir=' + base, '--datadir=' + dir]
if (!fs.existsSync(config)) {
  const root = random()
  if (oracle) {
    const init = dir + '.init'
    fs.writeFileSync(
      init,
      "ALTER USER 'root'@'localhost' IDENTIFIED BY '" + root + "';\n",
      { flag: 'wx' },
    )
    try {
      execFileSync(
        exe,
        [
          ...options,
          '--initialize-insecure',
          '--init-file=' + init,
          '--console',
        ],
        { windowsHide: true, stdio: 'inherit' },
      )
    } finally {
      fs.unlinkSync(init)
    }
  } else
    execFileSync(
      path.join(base, 'bin/mysql_install_db.exe'),
      ['--datadir=' + dir, '--password=' + root],
      { windowsHide: true, stdio: 'ignore' },
    )
  fs.writeFileSync(
    config,
    JSON.stringify({
      root,
      DB_PASSWORD: random(),
      JWT_ACCESS_SECRET: random(),
    }),
    { flag: 'wx' },
  )
}
const { root, DB_PASSWORD, JWT_ACCESS_SECRET } = JSON.parse(
  fs.readFileSync(config),
)
Object.assign(env, {
  DB_PASSWORD,
  JWT_ACCESS_SECRET,
  DB_HOST: '127.0.0.1',
  DB_PORT: oracle ? (test ? '33494' : '33493') : test ? '33492' : '33491',
  DB_USER: 'pixelquest',
  DB_NAME: 'pixelquest_db',
  PORT: '3781',
})
const db = spawn(
  exe,
  [
    ...options,
    '--bind-address=127.0.0.1',
    '--port=' + env.DB_PORT,
    '--console',
    ...(oracle
      ? ['--no-monitor', '--mysqlx=OFF', '--secure-file-priv=NULL']
      : []),
  ],
  { windowsHide: true, stdio: 'inherit' },
)
db.on('exit', () => process.exit(1))
const mysql = require('mysql2/promise')
if (oracle) env.DB_PUBLIC_KEY = path.join(dir, 'public_key.pem')
const connect = () =>
  mysql.createConnection({
    serverPublicKey: oracle ? fs.readFileSync(env.DB_PUBLIC_KEY) : undefined,
    host: env.DB_HOST,
    user: 'root',
    password: root,
    port: +env.DB_PORT,
  })
let stopping = false
async function stop(code) {
  if (stopping) return
  stopping = true
  if (require.cache[require.resolve('./db')]) await require('./db').pool.end()
  db.removeAllListeners('exit')
  const finished = new Promise((resolve) => db.once('exit', resolve))
  try {
    const c = await connect()
    await c.query('SHUTDOWN')
  } catch {}
  const result = await Promise.race([
    finished,
    new Promise((r) => setTimeout(() => r(-1), 15000)),
  ])
  if (result !== 0) code = 1
  process.exit(code)
}
async function start() {
  let c
  for (let i = 0; i < 60; i++) {
    try {
      c = await connect()
      break
    } catch (e) {
      if (i === 59) throw e
      await new Promise((r) => setTimeout(r, 250))
    }
  }
  await c.query(
    'CREATE DATABASE IF NOT EXISTS pixelquest_db CHARACTER SET utf8mb4',
  )
  await c.query(
    "CREATE USER IF NOT EXISTS 'pixelquest'@'localhost' IDENTIFIED BY ?",
    [DB_PASSWORD],
  )
  await c.query(
    "GRANT SELECT,INSERT,UPDATE,DELETE,CREATE,REFERENCES ON pixelquest_db.* TO 'pixelquest'@'localhost'",
  )
  if (oracle) {
    const readonly = dir + '.workbench.json'
    if (!fs.existsSync(readonly)) {
      fs.writeFileSync(
        readonly,
        JSON.stringify(
          {
            host: env.DB_HOST,
            port: Number(env.DB_PORT),
            user: 'pq_report',
            password: random(),
            database: env.DB_NAME,
          },
          null,
          2,
        ),
        { flag: 'wx' },
      )
    }
    const view = JSON.parse(fs.readFileSync(readonly))
    await c.query(
      "CREATE USER IF NOT EXISTS 'pq_report'@'localhost' IDENTIFIED BY ?",
      [view.password],
    )
    await require('./db').migrate()
    for (const table of [
      'heroes',
      'profiles',
      'items',
      'quests',
      'progress',
      'bag',
      'encounters',
      'drops',
      'loot_zones',
      'positions',
      'monsters',
      'regions',
      'offers',
      'history',
    ]) {
      await c.query(
        'GRANT SELECT ON pixelquest_db.' +
          table +
          " TO 'pq_report'@'localhost'",
      )
    }
    if (test) {
      const reader = await mysql.createConnection({
        ...view,
        serverPublicKey: fs.readFileSync(env.DB_PUBLIC_KEY),
      })
      const reports = fs.readFileSync(
        path.resolve(__dirname, '../database/workbench.sql'),
        'utf8',
      )
      for (const sql of reports.split(';').filter((s) => s.trim()))
        await reader.query(sql)
      await require('node:assert/strict').rejects(
        reader.query('SELECT id FROM users LIMIT 0'),
        { code: 'ER_TABLEACCESS_DENIED_ERROR' },
      )
      await reader.end()
      console.log('PASS Workbench read-only account isolation')
    }
  }
  console.log('Engine', (await c.query('SELECT VERSION() v'))[0][0].v)
  await c.end()
  process.on('SIGINT', () => stop(0))
  if (test) {
    await require('./test')()
    return stop(0)
  }
  if (process.argv[2] === 'admin') {
    const { pool, migrate } = require('./db')
    await migrate()
    const [result] = await pool.execute(
      'UPDATE users SET admin=1 WHERE username=?',
      [process.argv[3] || ''],
    )
    console.log(result.affectedRows ? 'Admin granted' : 'Account not found')
    return stop(result.affectedRows ? 0 : 1)
  }
  const server = await require('./server').start()
  server.on('error', (e) => {
    console.error(e.code)
    stop(1)
  })
  if (process.argv[2] === 'web') {
    if (!server.listening)
      await require('node:events').once(server, 'listening')
    console.log('http://127.0.0.1:3781/play/ - Ctrl+C to stop')
    const browser = spawn(
      'rundll32.exe',
      ['url.dll,FileProtocolHandler', 'http://127.0.0.1:3781/play/'],
      { windowsHide: true, stdio: 'ignore' },
    )
    browser.on('error', () => console.log('Open the URL manually'))
  }
  if (process.argv[2] === 'play') {
    if (!server.listening)
      await require('node:events').once(server, 'listening')
    const clean = { ...env }
    for (const key of [
      'DB_PASSWORD',
      'JWT_ACCESS_SECRET',
      'PQ_API',
      'PQ_SMOKE_PASSWORD',
    ])
      delete clean[key]
    const child = spawn(
      path.join(__dirname, '../build/PixelQuest.exe'),
      process.argv[3] === '--smoke' ? ['--smoke'] : [],
      { env: clean, stdio: 'inherit', windowsHide: true },
    )
    child.once('exit', (code) => stop(code ?? 1))
    child.once('error', () => stop(1))
  }
}
start().catch((e) => {
  console.error(
    e.code === 'ERR_ASSERTION' ? e.message : e.code || e.message,
    e.stack.split('\n')[1],
  )
  stop(1)
})
