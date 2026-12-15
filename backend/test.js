const assert = require('node:assert/strict')
module.exports = async () => {
  require('./cards-test')
  require('./encounter-test')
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
  assert.deepEqual(state.journey.offer,[])
  await act('card',0,{},400)
  await act('save', 0, { x: 300, y: 200 }, 400)
  const world=require('../game-client/world.json')
  const market=world.maps[0]
  const spot = ([x,y])=>({x,y})
  await act('buy', 1, {}, 400)
  await act('buy', 1, spot(market.sell), 400)
  await act('sell', 0, {...spot(market.buy),slot:0}, 400)
  await act('buy', 3, spot(market.buy), 400)
  await act('buy', 1, { ...spot(market.buy),quantity: -1 }, 400)
  await act('accept', 1)
  await act('portal',0,spot(market.gate))
  await act('hit', 0, { x: 385, y: 140 }, 400)
  await act('hit', 7, { x: 180, y: 480 }, 400)
  await act('hit', 10, { x: 385, y: 450 }, 400)
  console.log('PASS server obstruction, distance, wrong zone')
  await act('passage',0,{x:1480,y:210},400)
  await act('save',0,{x:1710,y:460},400)
  await act('portal',0,{x:1480,y:480},400)
  await act('dash',0,{x:385,y:450})
  await act('hurt',0,{x:385,y:450},400)
  await act('dash',0,{x:385,y:450},400)
  assert.equal(state.h.hp,100)
  for (const id of [0, 1, 2, 5, 8]) {
    await new Promise((r) => setTimeout(r, 1630))
    const [x, y] = require('../game-client/world.json').spawns[id]
    await act('skill', id, { x, y })
    await act('hit', id, { x, y }, 400)
  }
  assert.equal(state.h.lvl, 2)
  assert.equal(state.journey.cores,1)
  const beforeSpeed=state.stats.speed
  await act('core',2,{x:870,y:850})
  assert.equal(state.stats.speed,beforeSpeed+6)
  await act('core',2,{x:870,y:850},400)
  console.log('PASS blocked bypass, dash immunity, cooldown and level core')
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
  const hand = state.journey.offer
  assert.equal(new Set(hand).size,3)
  assert.deepEqual((await call(path)).journey.offer,hand)
  await act('card',99,{},400)
  await act('card',hand[0])
  await act('card',hand[1],{},400)
  assert.deepEqual((await call(path)).journey.deck,[hand[0]])
  console.log('PASS draft, invalid selection, spending once, persisted card')
  const payload = { version: state.h.version }
  await act('claim', 1, payload, 200, 'once')
  const balance = state.h.gold
  await act('claim', 1, payload, 200, 'once')
  assert.equal(state.h.gold, balance)
  await act('claim', 1, {}, 409)
  await act('buy', 3, { ...spot(market.buy),price: 0 })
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
  const race = { op: 'buy', id: 1, ...spot(market.buy), version: state.h.version }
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
  // Only the traversal fixtures start with previously cleared zones.
  const cleared = JSON.stringify({wins:[1,2,3,4,5],kills:[],branches:[],dash:0,cast:0,perks:[0,0,0]})
  await db.pool.execute('REPLACE INTO journey VALUES(?,?)',[hero.id,cleared])
  for (let zone = 1; zone <= 5; zone++) {
    if(zone>1)await act('passage',7,spot(world.links[7].slice(2)))
    await act('portal',0,spot(zone===1?market.gate:world.maps[zone-1].next))
    assert.equal(state.h.zone, zone)
    assert(state.mobs.length > 0)
    if(zone===2||zone===3){
      const config=require('../game-client/world.json')
      for(const [id,reverse] of [[0,false],[2,false],[2,true],[0,true],[1,false],[3,false],[3,true],[1,true]]){
        const [x,y]=config.links[id].slice(reverse?4:2)
        await act('passage',id,{x,y})
        const [ax,ay]=config.landings[id].slice(reverse?0:2)
        assert.deepEqual([state.h.x,state.h.y],[ax,ay])
        await act('save',0,{x:ax+8,y:ay+8})
      }
    }
  }
  for (let zone = 4; zone >= 0; zone--) {
    await act('portal', 0, { x: 96, y: 480 })
    assert.equal(state.h.zone, zone)
    if(zone){
      const {x,y}=state.h
      await act('save',0,{x:x-8,y})
      if(zone===1){
        await act('rescue',0,{x:1360,y:480})
        assert.equal(state.h.x,194)
      }
    }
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
    await use('buy', item, 0, ...market.buy)
    await use('use', 0, f.bag.find((s) => s.item === item).slot)
  }
  assert.equal(f.bag.filter((s) => s.slot >= 40).length, 8)
  assert(f.stats.attack > 40 && f.stats.defense >= 16 && f.stats.speed > 155)
  await use('unequip', 0, 46)
  const wallet=f.h.gold
  await use('sell', 0, f.bag.find((s) => s.item === 11).slot, ...market.sell)
  assert.equal(f.h.gold,wallet+50)
  console.log('PASS distinct village merchants, wrong counter rejected and sale credited')
  await db.pool.execute('REPLACE INTO journey VALUES(?,?)',[fighter.id,cleared])
  for(let z=1;z<=5;z++){
    if(z>1)await use('passage',7,0,...world.links[7].slice(2,4))
    await use('portal',0,0,...(z===1?market.gate:world.maps[z-1].next))
  }
  const boss = require('../game-client/world.json').spawns.findIndex(
    (p) => p[2] === 6,
  )
  await use('passage',0,0,1480,210)
  await use('passage',2,0,2600,860)
  await use('passage',5,0,3104,1440)
  await use('tick',0,0,4160,1440)
  assert(f.duel.cast.areas.length>0)
  await new Promise(r=>setTimeout(r,1570))
  await use('tick',0,0,4160,1440)
  assert(f.duel.prompt && f.h.hp<124)
  const pressed=f.duel.prompt.key
  await use('counter',boss,pressed,4160,1440)
  assert(f.damage>150 && !f.duel.prompt)
  await call('characters/'+fighter.id+'/action',{op:'counter',id:boss,slot:pressed,x:4160,y:1440,version:f.h.version},400)
  console.log('PASS dragon telegraph, damage, random counter and no replay')
  for(let i=0;i<24&&!f.h.victory;i++){
    if(f.duel?.prompt)await use('counter',boss,f.duel.prompt.key,4160,1440)
    else if(f.h.mp>=12&&!f.journey.castLeft)await use('skill',boss,0,4160,1440)
    else await use('hit',boss,0,4160,1440)
    await new Promise(r=>setTimeout(r,565))
  }
  assert.equal(f.h.victory, 1)
  console.log('PASS eight slots, unequip, sell, dragon victory')
  await login('tester')
  const initialDefense = state.stats.defense
  await db.pool.execute('INSERT INTO bag VALUES(?,38,50004,1)', [hero.id])
  await act('use', 0, { slot: 38 })
  state = await call(path)
  assert.equal(state.stats.defense, initialDefense + 6)
  assert(state.bag.some(s => s.slot === 41 && s.item === 50004))
  await act('unequip', 0, { slot: 41 })
  assert.equal(state.stats.defense, initialDefense)
  await act('use', 0, { slot: state.bag.find(s => s.item === 50004).slot })
  console.log('PASS body armor defense, reload, removal and re-equip')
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
      async () => {
        // Only the temporary browser fixture starts near Dragon.
        await db.pool.execute('UPDATE heroes SET zone=5,x=3990,y=1440,hp=100 WHERE id=?',[hero.id])
      },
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
  // Isolated fixture: speed up six fights without changing any live heroes.
  const mage = (await call('characters')).find(h => h.role_name === 'Mage')
  const storyPath = 'characters/' + mage.id
  await db.pool.execute('UPDATE heroes SET power=2000 WHERE id=?', [mage.id])
  let campaignHero = await call(storyPath)
  const { rollDrop, gear } = require('./loot')
  for (let zone = 0; zone < 6; zone++) {
    for (const boss of [false, true]) {
      const counts = { weapon: 0, armor: 0, amber: 0 }
      for (let r = 0; r < 100; r++) {
        const item = gear.get(rollDrop(zone, boss, r / 100))
        if (item) assert.equal(item.tier, boss ? zone + 1 : Math.max(1, zone))
        counts[item?.kind || 'amber']++
      }
      assert.deepEqual(counts, boss ? { weapon: 50, armor: 50, amber: 0 }
        : { weapon: 10, armor: 10, amber: 80 })
    }
  }
  const transfer = async (op, slot, status = 200) => {
    const next = await call(storyPath + '/action', {
      op, slot, x: campaignHero.h.x, y: campaignHero.h.y,
      version: campaignHero.h.version,
    }, status)
    if (next) campaignHero = next
  }
  assert.equal(campaignHero.items.filter(i => gear.has(i.id) && !i.available).length, 12)
  await db.pool.execute('INSERT INTO bag VALUES(?,38,50012,1),(?,39,50001,1)', [mage.id, mage.id])
  await transfer('use', 38, 400)
  const baseAttack = campaignHero.stats.attack
  await transfer('use', 39)
  assert.equal(campaignHero.stats.attack, baseAttack + 11)
  await transfer('deposit', 40, 400)
  await transfer('unequip', 40)
  await transfer('deposit', 0)
  await transfer('deposit', 38)
  campaignHero = await call(storyPath)
  assert.equal(campaignHero.vault[0].qty, 3)
  assert.equal(campaignHero.vault[1].item, 50012)
  assert.equal((await call('characters/' + fighter.id)).vault.length, 0)
  await transfer('unequip', 49, 400)
  await transfer('withdraw', 48)
  await transfer('withdraw', 48, 400)
  await transfer('withdraw', 49)
  const full = Array.from({length:40}, (_, k) => [mage.id, 48 + k, 1, 99])
  await db.pool.query('INSERT INTO bag VALUES ?', [full])
  await transfer('deposit', 0, 400)
  campaignHero = await call(storyPath)
  assert.equal(campaignHero.vault.length, 40)
  assert.equal(campaignHero.bag.find(s => s.slot === 0).qty, 3)
  await db.pool.execute('DELETE FROM bag WHERE hero=? AND slot>=48', [mage.id])
  console.log('PASS loot tiers, rates, equip limits, storage isolation, reload, full vault')
  async function storyAction(op, id, [x, y], status = 200) {
    const next = await call(storyPath + '/action', {
      op, id, x, y, version: campaignHero.h.version,
    }, status)
    if (next) campaignHero = next
  }
  await storyAction('save', 0, [3199, 1800], 400)
  await storyAction('storyStart', 0, [400, 352], 400)
  await storyAction('storyStart', 1, world.maps[0].story.npc, 409)
  for (const [zone, map] of world.maps.entries()) {
    const { npc, boss, gold } = map.story
    const bosses = world.spawns.filter(s => s[3] === zone && s[2] >= 6 && s[2] !== 7)
    assert.deepEqual(bosses, zone ? [world.spawns[boss]] : [])
    assert.equal(campaignHero.h.zone, zone)
    await storyAction('storyStart', zone, npc)
    await storyAction('storyClaim', zone, npc, 409)
    await new Promise(resolve => setTimeout(resolve, 310))
    if (!zone) {
      const dummy = map.story.dummy
      const position = world.spawns[dummy]
      const before = campaignHero
      await storyAction('hurt', dummy, position, 400)
      await storyAction('hit', dummy, npc, 400)
      await storyAction('hit', dummy, position)
      await new Promise(resolve => setTimeout(resolve, 580))
      await storyAction('skill', dummy, position)
      assert(campaignHero.damage > 0)
      for (const key of ['gold','xp','hp','mp','lvl'])
        assert.equal(campaignHero.h[key], before.h[key])
      assert.deepEqual(campaignHero.drops, before.drops)
      assert.deepEqual(campaignHero.progress, before.progress)
      assert.equal(campaignHero.mobs[0].hp, 1)
      console.log('PASS stationary dummy, free practice, no damage, loot or XP farming')
    } else {
      const clearRoom=async room=>{
        const ids=world.spawns.map((s,i)=>[s,i]).filter(([s])=>s[3]===zone &&
          require('./journey').room(...s)===room && s[2]<6).slice(0,2)
        assert.equal(ids.length,2)
        for(const [pos,i] of ids){
          await new Promise(r=>setTimeout(r,530))
          await storyAction('hit',i,pos)
        }
      }
      await clearRoom(0)
      if(zone===1){
        await storyAction('passage',1,[800,862])
        await clearRoom(2)
        await storyAction('passage',1,world.links[1].slice(4))
      }
      const south=zone%2===0
      await storyAction('passage',south?1:0,south?[800,862]:[1480,210])
      await clearRoom(south?2:1)
      assert(campaignHero.journey.open[3])
      if(zone===1)assert.equal(campaignHero.journey.cores,1+Math.floor(campaignHero.h.lvl/2))
      await storyAction('passage',south?3:2,south?[1490,1440]:[2600,860])
      await storyAction('passage',5,world.links[5].slice(2),400)
      await clearRoom(3)
      assert(campaignHero.journey.open[5])
      await storyAction('passage',5,world.links[5].slice(2))
      await new Promise(r=>setTimeout(r,530))
      await storyAction('hit', boss, world.spawns[boss])
      const prize = campaignHero.drops.at(-1)
      assert.equal(gear.get(prize.item).tier, zone + 1)
      await storyAction('pickup', prize.id, [prize.x, prize.y])
      assert(campaignHero.bag.some(s => s.item === prize.item))
      assert(campaignHero.journey.won)
      await storyAction('rescue',0,world.spawns[boss])
    }
    campaignHero = await call(storyPath)
    assert.equal(campaignHero.story.stage, 2)
    const before = campaignHero.h.gold
    await storyAction('storyClaim', zone, npc)
    assert.equal(campaignHero.h.gold, before + gold)
    await storyAction('storyClaim', zone, npc, 409)
    campaignHero = await call(storyPath)
    assert.deepEqual(campaignHero.story, { chapter: zone + 1, stage: 0 })
    if(zone>0&&zone<5)await storyAction('passage',7,world.links[7].slice(2))
    if (zone < 5) await storyAction('portal', 0, map.next || map.gate)
  }
  console.log('PASS six story guides, five bosses, rewards, reload and duplicate rejection')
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
  const fixtures = Array.from({ length: 21 }, (_, i) =>
    ['pageuser' + i, 'pageuser' + i + '@test.net', 'disabled'])
  await db.pool.query('INSERT INTO users(username,email,passhash) VALUES ?', [fixtures])
  const firstPage = await call('admin/dashboard?accounts=1')
  assert.equal(firstPage.users.length, 20)
  assert.equal(firstPage.users[0].username, 'pageuser20')
  assert.equal(firstPage.moreUsers, true)
  assert(firstPage.admins.some(u => u.username === 'second'))
  const secondPage = await call('admin/dashboard?accounts=1&page=2')
  assert(secondPage.users.some(u => u.username === 'tester'))
  assert.equal(secondPage.moreUsers, false)
  console.log('PASS newest-first pagination and separate admins')
  auth = player
  await call(path, undefined, 401)
  console.log('PASS admin RBAC, changes, audit and lock')

  server.close()
}
