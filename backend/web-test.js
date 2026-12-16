const { chromium } = require('../.deps/node_modules/playwright-core')
const assert = require('node:assert/strict')
const path = require('node:path')
module.exports = async function (browserUrl, password, login, prepareArena) {
  const browser = await chromium.launch({
    executablePath:
      process.env.PQ_CHROME ||
      path.join(
        process.env.ProgramFiles,
        'Google/Chrome/Application/chrome.exe',
      ),
    headless: true,
    args: ['--enable-unsafe-swiftshader'],
  })
  const failedActions=[]
  const tab = await browser.newPage({ viewport: { width: 1280, height: 860 } })
  tab.setDefaultTimeout(12000)
  tab.on('pageerror', (e) => console.log('WEB ERROR', e.message.slice(0, 350)))
  tab.on('console', (m) => {
    if (m.type() === 'error' || m.type() === 'warning')
      console.log('WEB', m.text().slice(0, 240))
  })
  tab.on('response', (r) => {
    if(r.url().endsWith('/action')&&!r.ok()){
      failedActions.push([r.request().postDataJSON().op,r.status()])
    }
    if (r.url().includes('/api/'))
      console.log('HTTP', r.status(), r.url().split('/api/')[1])
  })
  const sleep = (n) => tab.waitForTimeout(n)
  const click = async (x, y) => {
    const box = await tab.locator('canvas').boundingBox()
    await tab.mouse.click(box.x + x, box.y + y, { delay: 180 })
    await sleep(420)
  }
  const press = async (k) => {
    await tab.keyboard.press(k, { delay: 100 })
    await sleep(140)
  }
  const wait = async (path, fn) => {
    const p = tab.waitForResponse((r) => r.url().endsWith(path))
    await fn()
    const r = await p
    assert.equal(r.status(), 200)
    await sleep(500)
    return (await r.json()).data
  }
  try {
    await tab.goto(browserUrl + '/')
    await tab.fill('#user', login)
    await tab.fill('#password', password)
    await tab.click('#login button')
    await tab.waitForSelector('#msg:has-text("Cần quyền quản trị")')
    assert(await tab.locator('#dash').isHidden())
    await tab.fill('#user', 'second')
    await tab.fill('#password', password)
    await tab.click('#login button')
    await tab.waitForSelector('#contents table')
    assert.equal(await tab.locator('#admins tr:nth-child(2) td:nth-child(2)').innerText(), 'second')
    assert(!(await tab.locator('#admins').innerText()).includes(login))
    assert(await tab.locator('#users').isVisible())
    assert.equal(await tab.locator('#users tr:nth-child(2) td:nth-child(2)').innerText(), login)
    assert.equal(await tab.locator('#admins button').count(), 0)
    assert.equal(await tab.locator('#users button').innerText(), 'Khóa')
    const registration = await tab.request.post(browserUrl + '/api/v1/auth/register', {
      data: { username: 'newplayer', email: 'newplayer@test.net', password, confirm: password },
    })
    assert(registration.ok())
    await tab.waitForSelector('#users tr:nth-child(2) td:nth-child(2):has-text("newplayer")')
    assert(!(await tab.locator('#admins').innerText()).includes('newplayer'))
    await tab.fill('#search', login)
    await tab.click('#filter button.btn-warning')
    await tab.waitForSelector('#users tr:nth-child(2) td:nth-child(2):has-text("tester")')
    await tab.click('#latest')
    await tab.waitForSelector('#users tr:nth-child(2) td:nth-child(2):has-text("newplayer")')
    console.log('PASS new account automatically visible before login, search and latest')
    console.log('PASS player login denied, separate admin and player lists')
    await tab.selectOption('#catalog', 'regions')
    assert.equal(await tab.locator('#contents tr').count(), 7)
    assert((await tab.locator('#contents').innerText()).includes('Làng Tân Thủ'))
    await tab.selectOption('#catalog', 'monsters')
    assert((await tab.locator('#contents').innerText()).includes('Moonfang'))
    console.log('PASS admin browser login, dashboard, catalog')
    await tab.goto(browserUrl + '/play/')
    await tab.waitForFunction(
      () => document.querySelector('#info').textContent === 'Con đường Hổ Phách',
    )
    await sleep(1300)
    await tab.locator('canvas').screenshot({path:'.deps/ui-login.png'})
    await click(897, 260)
    await tab.keyboard.type(login, { delay: 95 })
    await press('Tab')
    await tab.keyboard.type(password, { delay: 75 })
    await wait('/characters', () => press('Enter'))
    await tab.locator('canvas').screenshot({path:'.deps/ui-lobby.png'})
    const observe = (op,timeout=12000) => tab.waitForResponse(r => r.url().endsWith('/action') &&
      r.request().postDataJSON()?.op===op && r.ok(),{timeout}).then(r=>r.json()).then(r=>r.data)
    const canvas=tab.locator('canvas')
    const capture=async name=>canvas.screenshot({path:'.deps/'+name+'.png'})
    const first = await wait('/characters/1', () => click(880, 240))
    assert.equal(first.journey.draws,3)
    await press('Escape')
    await press('ArrowRight')
    await capture('draft-forced')
    const choice=observe('card')
    await press('Enter')
    const filled=await choice
    assert.equal(filled.journey.deck.at(-1),first.journey.offer[1])
    await capture('draft-reveal')
    await sleep(1250)
    await press('4')
    await capture('draft-replace')
    const replace=observe('card')
    await press('Enter')
    const picked=await replace
    assert.equal(picked.journey.deck[3],filled.journey.offer[0])
    assert.equal(picked.journey.deck.length,4)
    assert.equal(picked.now,filled.now)
    await sleep(1320)
    const keeping=observe('keepCards')
    const resumed=observe('tick')
    await press('h')
    const kept=await keeping
    assert.deepEqual(kept.journey.deck,picked.journey.deck)
    assert.equal(kept.now,filled.now)
    assert.equal((await resumed).journey.draws,0)
    console.log('PASS replacement in slot four, keep current deck, simulation clock paused')
    console.log('PASS automatic draft blocks Escape, reveals then resumes')
    await sleep(550)
    const bounds=await canvas.boundingBox()
    await tab.mouse.move(bounds.x+278,bounds.y+663)
    await sleep(680)
    await capture('ability-tooltip')
    await press('p')
    await capture('spellbook')
    await press('Escape')
    await press('g')
    await capture('forge-menu')
    const forging=observe('forge')
    await press('Enter')
    const forged=await forging
    assert(forged.bag.some(o=>o.item===60001&&o.rank===1))
    await capture('forge-success')
    await press('Escape')
    await sleep(280)
    console.log('PASS forge keyboard, preview and skill book')
    await press('i')
    await click(902,408)
    const bare=await wait('/action',()=>click(485,522))
    assert(!bare.bag.some(i=>i.slot===41))
    const armor=bare.bag.find(i=>i.item===50004 && i.slot<40)
    await click(305+53*(armor.slot%8),233+45*Math.floor(armor.slot/8))
    await tab.locator('canvas').screenshot({path:'.deps/armor-compare.png'})
    const dressed=await wait('/action',()=>click(485,522))
    assert.equal(dressed.stats.defense,bare.stats.defense+6)
    await click(785,407)
    const unarmed=await wait('/action',()=>click(485,522))
    const bow=unarmed.bag.find(i=>i.item===3 && i.slot<40)
    await click(305+53*(bow.slot%8),233+45*Math.floor(bow.slot/8))
    const armed=await wait('/action',()=>click(485,522))
    assert(armed.bag.some(i=>i.slot===40&&i.item===3))
    console.log('PASS inventory mouse unequip, compare, equip armor and weapon')
    await press('Escape')
    for(const [i,key] of [[1,'u'],[2,'o']]){
      const ability=observe('skill')
      await tab.keyboard.down(key)
      const result=await ability
      await tab.keyboard.up(key)
      assert(result.spells[i].left>0 && result.damage>0)
      assert(result.compact && !result.items && result.impacts.length===1)
      assert.equal(result.h.mp,60)
      await sleep(740)
    }
    console.log('PASS level unlocked U, O on the dummy with independent cooldowns')
    await tab.keyboard.down('d')
    await sleep(780)
    await tab.keyboard.up('d')
    await press('t')
    await press('Escape')
    await press('Escape')
    const after = await wait('/action', () => click(600, 350))
    assert(after.h.x > first.h.x, 'Keyboard motion')
    const reload = await wait('/characters/1', () => click(880, 240))
    assert.equal(reload.h.x, after.h.x)
    assert.deepEqual(reload.journey.deck,picked.journey.deck)
    console.log('PASS keyboard card selection and reload')
    console.log(
      'PASS WebAssembly keyboard login, movement, save and reload',
      first.h.x,
      after.h.x,
    )
    const forest = await wait('/action', () => press('e'))
    assert.equal(forest.h.zone, 1)
    const hit = tab.waitForResponse(
      (r) =>
        r.url().endsWith('/action') &&
        r.request().postDataJSON()?.op === 'hit' &&
        r.ok(),
    )
    await tab.keyboard.down('j')
    const damage = (await (await hit).json()).data.damage
    await tab.keyboard.up('j')
    assert(damage > 0)
    console.log('PASS keyboard E -> forest, J -> server damage', damage)
    const dodge = observe('dash')
    await press('Space')
    assert((await dodge).journey.dashLeft>0)
    const home = observe('rescue')
    await press('r')
    assert.equal((await home).h.x,194)
    await tab.keyboard.down('d')
    await sleep(820)
    await tab.keyboard.up('d')
    const cast = observe('skill')
    await tab.keyboard.down('k')
    assert((await cast).journey.castLeft>0)
    await tab.keyboard.up('k')
    console.log('PASS keyboard dash, rescue, skill cooldown')
    await press('Escape')
    await wait('/characters',()=>click(600,350))
    await prepareArena('dead')
    const fallen=await wait('/characters/1',()=>click(880,240))
    assert.equal(fallen.h.dead,1)
    await capture('defeat')
    const revived=observe('respawn')
    await press('Enter')
    const live=await revived
    assert.deepEqual([live.h.zone,live.h.hp,live.h.dead,live.h.mp],[0,live.stats.maxHp,0,60])
    assert(live.bag.some(o=>o.item===60001&&o.rank===1))
    await sleep(640)
    await capture('revived')
    await press('Escape')
    await wait('/characters',()=>click(600,350))
    console.log('PASS defeat, Enter to revive, kept gear, health and mana restored')
    await prepareArena('respawn')
    const waiting=await wait('/characters/1',()=>click(880,240))
    assert(waiting.journey.arena.done&&!waiting.mobs.length)
    const until=waiting.journey.arena.respawnAt
    assert(until-waiting.now>10000)
    await capture('respawn-timer')
    // Keep hands off the keyboard. The cleared room must wake itself.
    const returned=await observe('tick',25000)
    assert(returned.respawned&&returned.journey.complete[0])
    assert(returned.now>=until&&returned.now<until+3000)
    assert.equal(returned.journey.arena.wave,1)
    assert.equal(returned.mobs.length,3)
    assert(returned.mobs.every(m=>m.hp===m.maxhp&&m.hp>0))
    await sleep(300)
    await capture('respawn-returned')
    await press('Escape')
    await wait('/characters',()=>click(600,350))
    console.log('PASS WebAssembly idle room returns at 15 seconds without a key press')
    // Finish the last HP in the client and let the real boss timer elapse.
    // At 30 s the normal autosave and the wake-up tick may coincide.
    await prepareArena('moonfang')
    const encounter=await wait('/characters/1',()=>click(880,240))
    assert.equal(encounter.mobs.length,1)
    assert.equal(encounter.mobs[0].hp,1)
    const lastHit=observe('hit')
    await tab.keyboard.down('j')
    const down=await lastHit
    await tab.keyboard.up('j')
    assert(down.journey.arena.boss&&down.journey.arena.done&&!down.mobs.length)
    assert.equal(down.journey.arena.respawnAt-down.now,30000)
    await sleep(420)
    await capture('boss-respawn-timer')
    const auto=await tab.waitForResponse(r=>r.url().endsWith('/action')&&r.ok()&&
      ['tick','save'].includes(r.request().postDataJSON()?.op),{timeout:43000})
    const revivedBoss=(await auto.json()).data
    assert(revivedBoss.respawned&&revivedBoss.journey.won)
    assert(revivedBoss.now>=down.now+30000&&revivedBoss.now<down.now+33000)
    assert.equal(revivedBoss.mobs.length,1)
    assert.equal(revivedBoss.mobs[0].spawn_id,encounter.mobs[0].spawn_id)
    assert.equal(revivedBoss.mobs[0].hp,encounter.mobs[0].maxhp)
    assert.equal(revivedBoss.h.gold,down.h.gold)
    assert.deepEqual(revivedBoss.drops,down.drops)
    await sleep(310)
    await capture('boss-respawn-returned')
    await press('Escape')
    await wait('/characters',()=>click(600,350))
    console.log('PASS WebAssembly J defeats Moonfang, boss respawns after 30 seconds with no input and keeps loot')
    await prepareArena('boss')
    const windowOpened=tab.waitForResponse(async r=>{
      if(!r.url().endsWith('/action')||!r.ok())return false
      return !!(await r.json()).data.duel?.prompt
    },{timeout:20000})
    await wait('/characters/1',()=>click(880,240))
    const warning=(await (await windowOpened).json()).data
    const countered=observe('counter')
    await sleep(145)
    await press('zxhn'[warning.duel.prompt.key])
    assert((await countered).damage>0)
    assert.deepEqual(failedActions,[])
    console.log('PASS WebAssembly keyboard response to random Dragon prompt with no rejected game actions')
  } finally {
    await tab.screenshot({ path: '.deps/web-test.png' }).catch(() => {})
    await browser.close()
  }
}
