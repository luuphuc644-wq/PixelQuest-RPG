const { z } = require('zod')
module.exports = function (route, check) {
  route('get', '/admin/dashboard', async (q, b, u, r) => {
    const page = z.coerce
      .number()
      .int()
      .min(1)
      .max(10000)
      .parse(r.query.page || 1)
    const search = z
      .string()
      .max(32)
      .parse(r.query.search || '')
    const [stats] = await q(
      'SELECT COUNT(*) AS total,COALESCE(SUM(locked),0) AS locked,(SELECT COUNT(*) FROM heroes) AS heroes,(SELECT COUNT(*) FROM history WHERE action IN ("buy","sell")) AS trades FROM users',
    )
    const users = await q(
      'SELECT id,username,locked,admin,last_login FROM users WHERE admin=0 AND username LIKE ? ORDER BY id DESC LIMIT 21 OFFSET ' +
        (page - 1) * 20,
      ['%' + search + '%'],
    )
    const accounts = {
      stats,
      users: users.slice(0, 20),
      moreUsers: users.length > 20,
      admins: await q('SELECT id,username,locked,admin,last_login FROM users WHERE admin=1 ORDER BY id DESC'),
    }
    if (r.query.accounts === '1') return accounts
    return {
      ...accounts,
      heroes: await q(
        'SELECT id,name,owner,role_name,lvl,zone,gold FROM heroes JOIN profiles ON hero=id WHERE name LIKE ? ORDER BY id LIMIT 20 OFFSET ' +
          (page - 1) * 20,
        ['%' + search + '%'],
      ),
      activity: await q(
        'SELECT DATE_FORMAT(created,"%Y-%m-%d") AS day,COUNT(*) AS amount FROM users GROUP BY day ORDER BY day DESC LIMIT 14',
      ),
      classes: await q(
        'SELECT role_name,COUNT(*) AS amount FROM profiles GROUP BY role_name',
      ),
      monsters: await q('SELECT * FROM monsters ORDER BY id'),
      regions: await q('SELECT * FROM regions ORDER BY id'),
      offers: await q(
        'SELECT item AS id,name,available FROM offers JOIN items ON items.id=offers.item ORDER BY item',
      ),
      levels: await q(
        'SELECT lvl,COUNT(*) AS amount FROM heroes GROUP BY lvl ORDER BY lvl',
      ),
      items: await q('SELECT * FROM items'),
      quests: await q('SELECT * FROM quests'),
      history: await q('SELECT * FROM history ORDER BY id DESC LIMIT 30'),
    }
  })
  for (const [table, field] of [
    ['users', 'locked'],
    ['items', 'price'],
    ['quests', 'gold'],
  ]) {
    route('patch', '/admin/' + table + '/:id', async (q, b, u, r) => {
      const id = z.coerce.number().int().positive().parse(r.params.id)
      const value = z
        .number()
        .int()
        .min(table === 'items' ? 2 : 0)
        .max(table === 'users' ? 1 : 10000)
        .parse(b.value)
      const result = await q(
        'UPDATE ' +
          table +
          ' SET ' +
          field +
          '=? WHERE id=?' +
          (table === 'users' ? ' AND admin=0' : ''),
        [value, id],
      )
      check(result.affectedRows, 'Unavailable')
      if (table === 'users' && value)
        await q('DELETE FROM sessions WHERE user_id=?', [id])
      await q('INSERT INTO history(actor,action,detail) VALUES(?,?,?)', [
        u.id,
        field,
        table + ' #' + id + ' = ' + value,
      ])
      return { ok: true }
    })
  }

  const small = (min, max) => z.number().int().min(min).max(max)
  const flag = small(0, 1),
    name = z
      .string()
      .trim()
      .regex(/^[A-Za-z0-9 -]{2,22}$/)
  const definitions = {
    items: {
      name,
      price: small(2, 10000),
      bonus: small(0, 120),
      kind: z.enum([
        ...require('../game-client/world.json').slots,
        'potion',
        'mana',
        'material',
      ]),
    },
    quests: {
      name,
      target: small(-1, require('../game-client/world.json').types.length - 1),
      goal: small(1, 200),
      xp: small(0, 5000),
      gold: small(0, 10000),
    },
    monsters: {
      name,
      hp: small(1, 5000),
      damage: small(1, 100),
      speed: small(10, 230),
      gold: small(0, 1000),
      xp: small(0, 1000),
    },
    regions: { name, open_flag: flag },
    offers: { available: flag },
  }
  for (const [table, fields] of Object.entries(definitions)) {
    const editable = Object.keys(fields)
    route('patch', '/admin/content/' + table + '/:id', async (q, b, u, r) => {
      const id = small(0, 1000000).parse(Number(r.params.id))
      if(table==='offers' && require('./loot').gear.get(id)?.special)check(false,'Phần thưởng riêng của ải đặc biệt')
      const data = z.object(fields).partial().strict().parse(b)
      const cols = editable.filter((c) => c in data)
      check(cols.length, 'No changes')
      check(
        !(table === 'regions' && id === 0 && data.open_flag === 0),
        'Village must stay open',
      )
      check(
        !(table === 'items' && 'kind' in data),
        'Item category is permanent',
      )
      check(
        !(table === 'quests' && 'target' in data),
        'Quest target is permanent',
      )
      const key = table === 'offers' ? 'item' : 'id'
      const result = await q(
        'UPDATE ' +
          table +
          ' SET ' +
          cols.map((c) => c + '=?').join(',') +
          ' WHERE ' +
          key +
          '=?',
        [...cols.map((c) => data[c]), id],
      )
      check(result.affectedRows, 'Unknown row', 404)
      await q('INSERT INTO history(actor,action,detail) VALUES(?,?,?)', [
        u.id,
        'edit ' + table,
        (id + ' ' + JSON.stringify(data)).slice(0, 160),
      ])
      return { ok: true }
    })
    if (['items', 'quests'].includes(table))
      route('post', '/admin/content/' + table, async (q, b, u) => {
        const data = z.object(fields).strict().parse(b)
        const [row] = await q(
          'SELECT id FROM ' + table + ' ORDER BY id DESC LIMIT 1 FOR UPDATE',
        )
        const id = row.id + 1
        await q(
          'INSERT INTO ' +
            table +
            '(id,' +
            editable.join(',') +
            ') VALUES(?,' +
            editable.map(() => '?').join(',') +
            ')',
          [id, ...editable.map((k) => data[k])],
        )
        if (table === 'items' && data.kind !== 'material')
          await q('INSERT INTO offers(item) VALUES(?)', [id])
        await q('INSERT INTO history(actor,action,detail) VALUES(?,?,?)', [
          u.id,
          'create ' + table,
          id + ' ' + data.name,
        ])
        return { id }
      })
  }
}
