const assert = require('node:assert/strict')
module.exports = async () => {
  const db = require('./db')
  await db.migrate()
  await db.migrate()
  const server = require('./server').app.listen(0, '127.0.0.1')
  await require('node:events').once(server, 'listening')
  let auth = {}
  async function call(path, b, status = 200, key) {
    const r = await fetch(
      'http://127.0.0.1:' + server.address().port + '/api/v1/' + path,
      {
        method: b ? 'POST' : 'GET',
        headers: {
          'Content-Type': 'application/json',
          Authorization: 'Bearer ' + auth.access,
          ...(key ? { 'Idempotency-Key': key } : {}),
        },
        body: JSON.stringify(b),
      },
    )
    const result = await r.json()
    assert.equal(
      r.status,
      status,
      path + ' ' + r.status + ' ' + result.error?.message,
    )
    return result.data
  }
  const password = require('node:crypto').randomUUID()
  async function login(identifier) {
    auth = await call('auth/login', { identifier, password })
  }
  for (const username of ['tester', 'second']) {
    const b = {
      username,
      email: username + '@test.net',
      password,
      confirm: password,
    }
    await call('auth/register', b)
    await call('auth/register', b, 409)
  }
  await call(
    'auth/login',
    { identifier: 'tester', password: password + 'x' },
    401,
  )
  await login('tester')
  const old = auth.refresh
  auth = await call('auth/refresh', { refresh: old })
  await call('auth/refresh', { refresh: old }, 401)
  const [hero] = await call('characters', { name: 'Aster' })
  assert.equal((await call('characters')).length, 1)
  console.log('PASS migration, register, login, rotation, character')
  const path = 'characters/' + hero.id
  await login('second')
  await call(path, undefined, 404)
  await login('tester')
  let state = await call(path)
  const act = async (op, id, extra = {}, status = 200, key) => {
    const result = await call(
      path + '/action',
      { op, id, version: state.h.version, x: 640, y: 460, ...extra },
      status,
      key,
    )
    if (result) state = result
  }
  await act('save', 0, { x: 300, y: 200 }, 400)
  await act('buy', 3, {}, 400)
  await act('buy', 1, { quantity: -1 }, 400)
  await act('accept', 1)
  await act('portal', 0, { x: 1470, y: 480 })
  await act('hit', 0, { x: 385, y: 140 }, 400)
  await act('hit', 7, { x: 180, y: 480 }, 400)
  await act('hit', 10, { x: 385, y: 450 }, 400)
  console.log('PASS server obstruction, distance, wrong zone')
  for (const id of [0, 1, 2, 5, 8]) {
    await new Promise((r) => setTimeout(r, 580))
    const [x, y] = require('../game-client/world.json').spawns[id]
    await act('skill', id, { x, y })
    await act('hit', id, { x, y }, 400)
  }
  assert.equal(state.h.lvl, 2)
  assert.equal(state.drops.length, 5)
  const drop = state.drops.at(-1)
  await act('pickup', drop.id, { x: drop.x, y: drop.y })
  await act('pickup', drop.id, { x: drop.x, y: drop.y }, 400)
  await act('split', 0, { slot: 0, to: 37 })
  await act('move', 0, { slot: 37, to: 0 })
  await act('sort')
  assert.equal(state.bag.find((s) => s.item === 1).qty, 3)
  console.log('PASS pickup once, split, merge and sort')

  await act('portal', 0, { x: 96, y: 480 })
  const payload = { version: state.h.version }
  await act('claim', 1, payload, 200, 'once')
  const balance = state.h.gold
  await act('claim', 1, payload, 200, 'once')
  assert.equal(state.h.gold, balance)
  await act('claim', 1, {}, 409)
  await act('buy', 3, { price: 0 })
  assert.equal(state.h.gold, balance - 60)
  await act('use', 0, { slot: state.bag.find((s) => s.item === 3).slot })
  await act('learn', 2, {}, 400)
  await act('learn', 0)
  await act('learn', 0, {}, 400)
  await act('learn', 2)
  assert.equal(state.stats.crit, 25)
  await act('save', 0, { version: 0 }, 409)
  await call('auth/logout', {})
  await call(path, undefined, 401)
  await login('tester')
  assert((await call(path)).bag.some((s) => s.slot === 40))
  console.log(
    'PASS ownership, collision, shop, combat, level, claim, equip, conflict, reload',
  )
  const race = { op: 'buy', id: 1, x: 640, y: 464, version: state.h.version }
  const copies = await Promise.all(
    [1, 2].map(() => call(path + '/action', race, 200, 'same-request')),
  )
  assert.equal(copies[0].h.gold, state.h.gold - 10)
  assert.equal(copies[1].h.gold, copies[0].h.gold)
  await call(path + '/action', { ...race, id: 2 }, 409, 'same-request')
  console.log('PASS concurrent duplicate purchase')
  state = copies[0]
  await login('second')
  for (const role of ['Warrior', 'Mage', 'Assassin']) {
    const list = await call('characters', { name: role, class: role })
    assert.equal(list.at(-1).role_name, role)
  }
  await call('characters', { name: 'Extra' }, 400)
  await login('tester')
  for (let zone = 1; zone <= 5; zone++) {
    await act('portal', 0, { x: 1480, y: 480 })
    assert.equal(state.h.zone, zone)
    assert(state.mobs.length > 0)
  }
  for (let zone = 4; zone >= 0; zone--) {
    await act('portal', 0, { x: 96, y: 480 })
    assert.equal(state.h.zone, zone)
  }
  console.log('PASS classes, skill prerequisites, all six maps')
  await login('second')
  const fighter = (await call('characters'))[0]
  await db.pool.execute('UPDATE heroes SET gold=2000 WHERE id=?', [fighter.id])
  let f = await call('characters/' + fighter.id)
  async function use(op, id, slot, x = 640, y = 460) {
    f = await call('characters/' + fighter.id + '/action', {
      op,
      id,
      slot,
      x,
      y,
      version: f.h.version,
    })
  }
  for (const item of [13, 4, 7, 8, 9, 10, 11, 12]) {
    await use('buy', item)
    await use('use', 0, f.bag.find((s) => s.item === item).slot)
  }
  assert.equal(f.bag.filter((s) => s.slot >= 40).length, 8)
  assert(f.stats.attack > 40 && f.stats.defense >= 16 && f.stats.speed > 155)
  await use('unequip', 0, 46)
  await use('sell', 0, f.bag.find((s) => s.item === 11).slot)
  for (let z = 1; z <= 5; z++) await use('portal', 0, 0, 1480, 480)
  const boss = require('../game-client/world.json').spawns.findIndex(
    (p) => p[2] === 6,
  )
  for (let i = 0; i < 5 && !f.h.victory; i++) {
    await new Promise((r) => setTimeout(r, 580))
    await use('skill', boss, 0, 817, 490)
  }
  assert.equal(f.h.victory, 1)
  console.log('PASS eight slots, unequip, sell, dragon victory')
  await login('tester')
  // gui

  if (process.env.PQ_GUI) {
    const child = require('node:child_process').spawn(
      require('node:path').resolve(__dirname, '../build/PixelQuest.exe'),
      ['--smoke'],
      {
        windowsHide: true,
        env: {
          ...process.env,
          PQ_SMOKE_PASSWORD: password,
          PQ_API: 'http://127.0.0.1:' + server.address().port + '/api/v1/',
        },
        stdio: 'inherit',
        timeout: 30000,
      },
    )
    assert.equal(
      (await require('node:events').once(child, 'exit'))[0],
      0,
      'C++ smoke',
    )
    state = await call(path)
    assert.equal(state.h.zone, 1)
    await act('portal', 0, { x: 96, y: 480 })
    console.log('PASS C++ login/load/portal/render')
  }
  await call('admin/dashboard', undefined, 403)
  const player = auth
  await db.pool.execute('UPDATE users SET admin=1 WHERE username=?', ['second'])
  await login('second')
  if (process.env.PQ_WEB)
    await require('./web-test')(
      'http://127.0.0.1:' + server.address().port,
      password,
      'tester',
    )
  const dashboard = await call('admin/dashboard')
  const uid = dashboard.users.find((u) => u.username === 'tester').id
  for (const [resource, value] of [
    ['items/1', 19],
    ['quests/1', 60],
    ['users/' + uid, 1],
  ]) {
    const response = await fetch(
      'http://127.0.0.1:' + server.address().port + '/api/v1/admin/' + resource,
      {
        method: 'PATCH',
        headers: {
          Authorization: 'Bearer ' + auth.access,
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({ value }),
      },
    )
    assert.equal(response.status, 200)
  }
  assert.equal((await call('admin/dashboard')).history.length, 14)
  const offer = await call('admin/content/items', {
    name: 'Cloud band',
    price: 20,
    bonus: 4,
    kind: 'ring',
  })
  const quest = await call('admin/content/quests', {
    name: 'Sunrise',
    target: 0,
    goal: 2,
    xp: 45,
    gold: 5,
  })
  assert(offer.id > 15 && quest.id > 5)
  for (const [target, change] of [
    ['regions/3', { open_flag: 0 }],
    ['offers/' + offer.id, { available: 0 }],
    ['monsters/2', { damage: 17 }],
  ]) {
    const r = await fetch(
      'http://127.0.0.1:' +
        server.address().port +
        '/api/v1/admin/content/' +
        target,
      {
        method: 'PATCH',
        headers: {
          Authorization: 'Bearer ' + auth.access,
          'Content-Type': 'application/json',
        },
        body: JSON.stringify(change),
      },
    )
    assert.equal(r.status, 200, 'admin ' + target)
  }
  const latest = await call('admin/dashboard')
  assert.equal(latest.regions[3].open_flag, 0)
  assert.equal(latest.monsters[2].damage, 17)
  assert.equal(latest.offers.find((v) => v.id === offer.id).available, 0)
  console.log('PASS advanced admin catalogs')
  auth = player
  await call(path, undefined, 401)
  console.log('PASS admin RBAC, changes, audit and lock')

  server.close()
}
