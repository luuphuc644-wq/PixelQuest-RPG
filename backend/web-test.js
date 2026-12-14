const { chromium } = require('../.deps/node_modules/playwright-core')
const assert = require('node:assert/strict')
const path = require('node:path')
module.exports = async function (browserUrl, password, login) {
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
  const tab = await browser.newPage({ viewport: { width: 1280, height: 860 } })
  tab.setDefaultTimeout(12000)
  tab.on('pageerror', (e) => console.log('WEB ERROR', e.message.slice(0, 350)))
  tab.on('console', (m) => {
    if (m.type() === 'error' || m.type() === 'warning')
      console.log('WEB', m.text().slice(0, 240))
  })
  tab.on('response', (r) => {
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
    await tab.fill('#user', 'second')
    await tab.fill('#password', password)
    await tab.click('#login button')
    await tab.waitForSelector('#contents table')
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
    await click(515, 280)
    await tab.keyboard.type(login, { delay: 95 })
    await press('Tab')
    await tab.keyboard.type(password, { delay: 75 })
    await wait('/characters', () => press('Enter'))
    const first = await wait('/characters/1', () => click(520, 288))
    await tab.keyboard.down('d')
    await sleep(780)
    await tab.keyboard.up('d')
    await press('t')
    await press('Escape')
    await press('Escape')
    const after = await wait('/action', () => click(600, 350))
    assert(after.h.x > first.h.x, 'Keyboard motion')
    const reload = await wait('/characters/1', () => click(520, 288))
    assert.equal(reload.h.x, after.h.x)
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
  } finally {
    await tab.screenshot({ path: '.deps/web-test.png' }).catch(() => {})
    await browser.close()
  }
}
