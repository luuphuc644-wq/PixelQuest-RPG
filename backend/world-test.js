// Check that a character can walk from each entrance to the story objectives.
const assert = require('node:assert/strict')
const world = require('../game-client/world.json')
const { clear } = require('./combat')
const grid = n => Math.round(n / 16) * 16
const bosses = new Set()
for (const [zone, map] of world.maps.entries()) {
  const seen = new Set()
  const todo = [map.entry.map(grid)]
  const bounds = { blocks: map.blocks.map(([x, y, w, h]) =>
    [x - 12, y - 12, w + 24, h + 24]) }
  while (todo.length) {
    const [x, y] = todo.pop()
    const key = x + ',' + y
    if (seen.has(key) || x < 32 || y < 32 ||
        x > world.width - 32 || y > world.height - 32 ||
        !clear(bounds, x, y, x, y)) continue
    seen.add(key)
    todo.push([x+16,y], [x-16,y], [x,y+16], [x,y-16])
  }
  const spawns = world.spawns.filter(s => s[3] === zone)
  const boss = world.spawns[map.story.boss ?? map.story.dummy]
  assert.deepEqual(spawns.filter(s => s[2] >= 6 && s[2] !== 7), zone ? [boss] : [])
  assert(!bosses.has(boss[2]))
  bosses.add(boss[2])
  for (const [x,y] of [map.story.npc, map.gate, map.npc, map.next, ...spawns].filter(Boolean)) {
    assert(clear(bounds,x,y,x,y) && seen.has(grid(x)+','+grid(y)), map.name+' at '+x+','+y)
  }
  console.log('PASS', map.name, map.story.name, world.types[boss[2]][0], spawns.length)
}
