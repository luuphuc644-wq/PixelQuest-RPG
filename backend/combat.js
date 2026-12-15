const {maxHp,weapon}=require('./loadout')
const world = require('../game-client/world.json')
const journey=require('./journey')
const cards = require('./cards')
function clear(map, x, y, tx, ty) {
  // Segment/rectangle intersection using interval clipping on each axis.
  for (const [a, b, w, h] of map.blocks) {
    let lo = 0,
      hi = 1
    for (const [v, d, start, end] of [
      [x, tx - x, a, a + w],
      [y, ty - y, b, b + h],
    ]) {
      if (!d) {
        if (v < start || v > end) lo = 2
        continue
      }
      const t1 = (start - v) / d,
        t2 = (end - v) / d
      lo = Math.max(lo, Math.min(t1, t2))
      hi = Math.min(hi, Math.max(t1, t2))
    }
    if (lo <= hi) return false
  }
  return true
}
function stats(h, bag, items) {
  const [, skillRange, attack, defense, speed, crit] = world.classes.find(
    (c) => c[0] === h.role_name,
  )
  const gear = (slot) =>
    items.find((i) => i.id === bag.find((s) => s.slot === slot)?.item)?.bonus ||
    0
  const has = id => h.cards?.includes(id)
  const profile=weapon(bag.find(s=>s.slot===40)?.item,h.role_name)
  return {
    ...profile, maxHp:maxHp(h), skillRange,
    attack:
      14 +
      h.lvl * 2 +
      h.power + 2*h.perks[0] +
      attack +
      gear(40) +
      gear(46) +
      gear(47) +
      (h.talents & 1 ? 4 : 0),
    defense:
      defense + h.perks[1] + (has(cards.GUARD) && h.hp < .4*maxHp(h) ? 6 : 0) +
      gear(41) +
      gear(42) +
      gear(43) +
      gear(45) +
      (h.talents & 2 ? 3 : 0),
    speed: speed + 6*h.perks[2] + gear(44) + (has(cards.HASTE) ? 16 : 0),
    crit: Math.min(48,crit + (has(cards.FOCUS) ? 6 : 0) + (h.talents & 4 ? 15 : 0)),
    cost: (h.talents & 8 ? 7 : 12) - (has(cards.FLOW) ? 2 : 0),
    multiplier: h.talents & 16 ? 4 : 3,
  }
}
async function step(q, h, mobs, types, now, reset = false) {
  const map = world.maps[h.zone]
  const positions = await q('SELECT * FROM positions WHERE hero=?', [h.id])
  const rows = []
  for (const [i, [sx, sy, t, zone]] of world.spawns.entries()) {
    if (zone !== h.zone) continue
    const maxhp = Math.round(types[t].hp*journey.scale(zone,sx,sy,i===map.story.boss))
    const p = positions.find((v) => v.spawn_id === i)
    let m = mobs.find((v) => v.spawn_id === i)
    if (!m) {
      m = { spawn_id: i, hp: maxhp, revive: 0 }
      mobs.push(m)
    }
    m.maxhp=maxhp
    m.hp=Math.min(m.hp,maxhp)
    if (i === map.story.dummy) {
      // Ignore any position, health or respawn saved for the former village boss.
      Object.assign(m, { x: sx, y: sy, hp: 1, revive: 0 })
      continue
    }
    const fresh = reset || !p || !clear(map,p.x,p.y,p.x,p.y) || journey.room(p.x,p.y)!==journey.room(sx,sy) || p.updated < m.revive || now - p.updated > 30000
    m.x = fresh ? sx : p.x
    m.y = fresh ? sy : p.y
    if (!m.hp && m.revive <= now) m.hp = maxhp
    if (!fresh && m.hp) {
      const d = Math.hypot(h.x - m.x, h.y - m.y)
      const angry = i === map.story.boss && m.hp < maxhp / 2
      const chase =
        journey.room(h.x,h.y)===journey.room(sx,sy) && d < (angry ? 390 : 240) &&
        Math.hypot(h.x - sx, h.y - sy) < (angry ? 460 : 300)
      const dx = (chase ? h.x : sx + 28 * Math.sin(now / 1000 + i)) - m.x
      const dy = (chase ? h.y : sy + 22 * Math.cos(now / 1000 + i)) - m.y
      const len = Math.hypot(dx, dy)
      const travel = Math.min(
        Math.max(0, len - (chase ? 20 : 0)),
        (Math.max(0, Math.min(500, now - p.updated)) / 1000) *
          types[t].speed *
          (angry ? 1.55 : 1),
      )
      if (travel > 0) {
        const ax = m.x + (dx * travel) / len,
          ay = m.y + (dy * travel) / len
        if (clear(map, m.x, m.y, ax, m.y)) m.x = ax
        if (clear(map, m.x, m.y, m.x, ay)) m.y = ay
      }
    }
    rows.push(h.id, i, m.x, m.y, now)
  }
  if (rows.length)
    await q(
      'REPLACE INTO positions VALUES ' +
        Array(rows.length / 5)
          .fill('(?,?,?,?,?)')
          .join(','),
      rows,
    )
}
module.exports = { clear, stats, step }
