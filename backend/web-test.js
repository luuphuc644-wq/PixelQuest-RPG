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
    const first = await wait('/characters/1', () => click(880, 240))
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
    await press('v')
    await press('ArrowRight')
    const picked = await wait('/action', () => press('Enter'))
    assert.equal(picked.journey.deck.at(-1),first.journey.offer[1])
    await press('Escape')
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
    const observe = op => tab.waitForResponse(r => r.url().endsWith('/action') &&
      r.request().postDataJSON()?.op===op && r.ok()).then(r=>r.json()).then(r=>r.data)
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
    await prepareArena()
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
