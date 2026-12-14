const combat = require('./combat')
const { gear, rollDrop } = require('./loot')
const { z } = require('zod'),
  world = require('../game-client/world.json')
const int = z.number().int().min(0).max(1e9)
module.exports = function (route, check) {
  async function play(q, b, u, r) {
    const [h] = await q(
      'SELECT * FROM heroes WHERE id=? AND owner=? FOR UPDATE',
      [int.parse(+r.params.id), u.id],
    )
    check(h, 'Hero unavailable', 404)
    Object.assign(
      h,
      (
        await q('SELECT role_name,talents,victory FROM profiles WHERE hero=?', [
          h.id,
        ])
      )[0],
    )
    const items = await q(
      'SELECT i.*,COALESCE(o.available,0) AS available FROM items i LEFT JOIN offers o ON o.item=i.id ORDER BY i.id',
    )
    for (const i of items) i.tier = gear.get(i.id)?.tier ?? (world.slots.includes(i.kind) ? 1 : 0)
    const types = await q('SELECT * FROM monsters ORDER BY id')
    const regions = await q('SELECT * FROM regions ORDER BY id')
    const quests = await q('SELECT * FROM quests ORDER BY id')
    const bag = await q(
      'SELECT slot,item,qty FROM bag WHERE hero=? ORDER BY slot',
      [h.id],
    )
    const progress = await q('SELECT * FROM progress WHERE hero=?', [h.id])
    const [story = { chapter: 0, stage: 0 }] = await q(
      'SELECT chapter,stage FROM campaign WHERE hero=?', [h.id],
    )
    // 0: waiting for a guide, 1: hunting, 2: return to the guide.
    async function saveStory(stage) {
      story.stage = stage
      await q('REPLACE INTO campaign(hero,chapter,stage) VALUES(?,?,?)',
        [h.id, story.chapter, stage])
    }
    const drops = await q(
      'SELECT d.id,item,x,y,COALESCE(l.zone,1) AS zone FROM drops d LEFT JOIN loot_zones l ON d.id=l.drop_id WHERE hero=? ORDER BY id',
      [h.id],
    )
    const mobs = await q('SELECT * FROM encounters WHERE hero=?', [h.id])
    const item = (id) => items.find((i) => i.id === id),
      at = (slot) => bag.find((s) => s.slot === slot)
    let lootName = '',
      dirty = false,
      damage = 0,
      loot = 0
    function add(id, n = 1, start = 0) {
      dirty = true
      while (n > 0) {
        let s = bag.find((s) => s.slot >= start && s.slot < start + 40 && s.item === id && s.qty < 99)
        if (!s) {
          let slot = start
          while (at(slot)) slot++
          check(slot < start + 40, start ? 'Vault full' : 'Bag full')
          s = { slot, item: id, qty: 0 }
          bag.push(s)
        }
        const count = Math.min(n, 99 - s.qty)
        s.qty += count
        n -= count
      }
    }
    function remove(s, n = 1) {
      dirty = true
      check(s && s.qty >= n, 'Missing item')
      s.qty -= n
      if (!s.qty) bag.splice(bag.indexOf(s), 1)
    }
    function reward(xp, gold) {
      h.gold += gold
      h.xp += xp
      while (h.xp >= 100 * h.lvl) {
        h.xp -= 100 * h.lvl
        h.lvl++
        h.hp = 90 + h.lvl * 10
        h.mp = 60
        h.points += 2
      }
    }
    const now = Date.now(),
      { op, id } = b
    const stats = combat.stats(h, bag, items)
    if (r.method === 'POST') {
      check(int.parse(b.version) === h.version, 'Reload hero', 409)
      check(!h.dead || op === 'respawn', 'Respawn first')
      const map = world.maps[h.zone]
      const x = int.parse(b.x),
        y = int.parse(b.y),
        near = (p, d) => Math.hypot(x - p[0], y - p[1]) <= d
      check(
        x >= 32 &&
          x <= world.width - 32 &&
          y >= 32 &&
          y <= world.height - 32 &&
          !map.blocks.some(
            ([a, c, w, d]) =>
              x > a - 12 && x < a + w + 12 && y > c - 12 && y < c + d + 12,
          ),
        'Blocked position',
      )
      h.x = x
      h.y = y
      if (['buy', 'sell', 'accept', 'claim', 'heal'].includes(op))
        check(!h.zone && near(map.npc, 110), 'Visit the keeper')
      await combat.step(q, h, mobs, types, now)
      if (op === 'storyStart' || op === 'storyClaim') {
        check(story.chapter === h.zone && id === h.zone, 'Wrong chapter', 409)
        check(near(map.story.npc, 108), 'Move closer to your guide')
        if (op === 'storyStart') {
          check(story.stage === 0, 'Chapter already started', 409)
          await saveStory(1)
        } else {
          check(story.stage === 2, h.zone ? 'Defeat the boss first' : 'Hit the dummy first', 409)
          reward(map.story.xp, map.story.gold)
          story.chapter++
          await saveStory(0)
        }
      } else if (op === 'portal') {
        const forward = map.next && near(map.next, 88)
        check(forward || near(map.gate, 88), 'Move to gate')
        const dest = !h.zone ? 1 : h.zone + (forward ? 1 : -1)
        check(dest < h.zone || regions[dest]?.open_flag, 'Region closed')
        h.zone = dest
        ;[h.x, h.y] =
          dest > 0 && !forward && dest < world.maps.indexOf(map)
            ? [1360, 480]
            : world.maps[dest].entry
        await combat.step(q, h, mobs, types, now, true)
      } else if (op === 'learn') {
        const talent = world.skills[int.parse(id)]
        check(
          talent &&
            h.points > 0 &&
            !(h.talents & (1 << id)) &&
            (h.talents & talent[1]) === talent[1],
          'Need points or prerequisite',
        )
        h.points--
        h.talents |= 1 << id
        await q('UPDATE profiles SET talents=? WHERE hero=?', [h.talents, h.id])
      } else if (op === 'heal') {
        h.hp = 90 + 10 * h.lvl
        h.mp = 60
      } else if (op === 'respawn') {
        check(h.dead)
        Object.assign(h, {
          dead: 0,
          hp: 90 + 10 * h.lvl,
          mp: 60,
          x: 400,
          y: 352,
          zone: 0,
        })
      } else if (op === 'power') {
        check(h.points > 0, 'No points')
        h.points--
        h.power++
      } else if (op === 'pickup') {
        const drop = drops.find((d) => d.id === id)
        check(
          drop && h.zone === drop.zone && near([drop.x, drop.y], 96),
          'Move closer to the loot',
        )
        add(drop.item)
        lootName = item(drop.item).name
        await q('DELETE FROM drops WHERE id=? AND hero=?', [drop.id, h.id])
        drops.splice(drops.indexOf(drop), 1)
      } else if (op === 'deposit' || op === 'withdraw') {
        const source = at(int.parse(b.slot))
        const start = op === 'deposit' ? 0 : 48
        check(source && source.slot >= start && source.slot < start + 40, 'Invalid storage slot')
        add(source.item, source.qty, start === 0 ? 48 : 0)
        remove(source, source.qty)
      } else if (op === 'sort') {
        const contents = bag
          .filter((s) => s.slot < 40)
          .sort((a, b) => a.item - b.item)
        for (const s of contents) bag.splice(bag.indexOf(s), 1)
        for (const s of contents) add(s.item, s.qty)
      } else if (op === 'accept' || op === 'claim') {
        const quest = quests.find((v) => v.id === id)
        check(quest)
        const p = progress.find((v) => v.quest === id)
        if (op === 'accept') {
          check(!p, 'Already accepted')
          await q('INSERT INTO progress(hero,quest) VALUES(?,?)', [h.id, id])
          progress.push({ quest: id, kills: 0, claimed: 0 })
        } else {
          check(
            p && !p.claimed && p.kills >= quest.goal,
            'Quest unavailable',
            409,
          )
          p.claimed = 1
          reward(quest.xp, quest.gold)
          add(1, 2)
          await q('UPDATE progress SET claimed=1 WHERE hero=? AND quest=?', [
            h.id,
            id,
          ])
        }
      } else if (['hit', 'skill', 'hurt'].includes(op)) {
        const spawn = world.spawns[int.parse(id)]
        check(spawn && h.zone === spawn[3], 'Outside encounter')
        const { hp, damage: atk, gold, xp } = types[spawn[2]]
        let m = mobs.find((v) => v.spawn_id === id)
        check(
          m && near([m.x, m.y], op === 'hurt' ? 42 : stats.range),
          'Out of range',
        )
        check(combat.clear(map, x, y, m.x, m.y), 'Path blocked')
        check(m.revive <= now, 'Enemy defeated')
        if (!m.hp) m.hp = hp
        const training = id === map.story.dummy
        if (op === 'hurt') {
          check(!training, 'The dummy cannot attack')
          check(now - h.last_hit >= 700, 'Evaded')
          h.last_hit = now
          h.hp = Math.max(
            0,
            h.hp -
              Math.max(
                1,
                atk + (id === map.story.boss && m.hp < hp / 2 ? 6 : 0) - stats.defense,
              ),
          )
          h.dead = Number(!h.hp)
        } else {
          check(now - h.last_skill >= 300, 'Cooling down')
          const skill = op === 'skill'
          if (skill) {
            check(
              (training || h.mp >= stats.cost) && now - h.last_skill >= 550,
              'Need mana or cooldown',
            )
            if (!training) h.mp -= stats.cost
          }
          h.last_skill = now
          damage =
            stats.attack *
            (skill ? stats.multiplier : 1) *
            (Math.random() * 100 < stats.crit ? 2 : 1)
          if (training) {
            if (story.chapter === 0 && story.stage === 1) await saveStory(2)
          } else m.hp = Math.max(0, m.hp - damage)
          if (!m.hp) {
            m.revive = now + (id === map.story.boss ? 30000 : 10000)
            if (story.chapter === h.zone && story.stage === 1 && id === map.story.boss)
              await saveStory(2)
            loot = gold
            reward(xp, gold)
            h.mp = Math.min(60, h.mp + 4)
            if (spawn[2] === 6 && !h.victory) {
              h.victory = 1
              await q('UPDATE profiles SET victory=1 WHERE hero=?', [h.id])
            }
            if (drops.length < 40) {
              const itemId = rollDrop(h.zone, id === map.story.boss)
              lootName = item(itemId).name
              const drop = await q(
                'INSERT INTO drops(hero,item,x,y) VALUES(?,?,?,?)',
                [h.id, itemId, x, y],
              )
              await q('INSERT INTO loot_zones VALUES(?,?)', [
                drop.insertId,
                h.zone,
              ])
              drops.push({ id: drop.insertId, item: itemId, x, y, zone: h.zone })
            }
            for (const p of progress) {
              const t = quests.find((v) => v.id === p.quest)
              if (
                !p.claimed &&
                p.kills < t.goal &&
                [-1, spawn[2]].includes(t.target)
              ) {
                p.kills++
                await q(
                  'UPDATE progress SET kills=? WHERE hero=? AND quest=?',
                  [p.kills, h.id, p.quest],
                )
              }
            }
          }
          if (!training) await q('REPLACE INTO encounters VALUES(?,?,?,?)', [
            h.id,
            id,
            m.hp,
            m.revive,
          ])
        }
      } else if (op !== 'save' && op !== 'tick') {
        dirty = true
        const n = z
          .number()
          .int()
          .min(1)
          .max(99)
          .parse(b.quantity ?? 1)
        const s = at(b.slot),
          i = item(op === 'buy' ? id : s?.item)
        check(i, 'Select item')
        if (op === 'buy') {
          check(
            i.available && i.kind !== 'material' && h.gold >= i.price * n,
            'Not enough gold',
          )
          h.gold -= i.price * n
          add(i.id, n)
        } else if (op === 'unequip') {
          check(s.slot >= 40 && s.slot < 48)
          remove(s)
          add(i.id)
        } else {
          check(s.slot < 40)
          if (op === 'sell' || op === 'discard') {
            remove(s, n)
            if (op === 'sell') h.gold += Math.floor(i.price / 2) * n
          } else if (op === 'use') {
            if (i.kind === 'potion') {
              check(h.hp < 90 + 10 * h.lvl, 'HP full')
              h.hp = Math.min(90 + 10 * h.lvl, h.hp + i.bonus)
              remove(s)
            } else if (i.kind === 'mana') {
              check(h.mp < 60, 'Mana full')
              h.mp = Math.min(60, h.mp + i.bonus)
              remove(s)
            } else {
              check(world.slots.includes(i.kind), 'Cannot equip')
              check(h.lvl >= i.tier, 'Requires level ' + i.tier)
              const slot = 40 + world.slots.indexOf(i.kind),
                old = at(slot)
              remove(s)
              if (old) {
                remove(old)
                add(old.item)
              }
              bag.push({ item: i.id, slot, qty: 1 })
            }
          } else if (op === 'move' || op === 'split') {
            const to = int.parse(b.to)
            check(to < 40 && to !== s.slot)
            const dest = at(to)
            if (op === 'split') {
              check(!dest && n < s.qty)
              s.qty -= n
              bag.push({ slot: to, item: i.id, qty: n })
            } else if (dest?.item === i.id) {
              const count = Math.min(s.qty, 99 - dest.qty)
              dest.qty += count
              remove(s, count)
            } else {
              if (dest) dest.slot = s.slot
              s.slot = to
            }
          } else check(false)
        }
        if (['buy', 'sell'].includes(op))
          await q('INSERT INTO history(actor,action,detail) VALUES(?,?,?)', [
            u.id,
            op,
            h.name + ' ' + i.name + ' x' + n,
          ])
      }
      if (dirty) {
        await q('DELETE FROM bag WHERE hero=?', [h.id])
        for (const s of bag)
          await q('INSERT INTO bag VALUES(?,?,?,?)', [
            h.id,
            s.slot,
            s.item,
            s.qty,
          ])
      }
      h.version++
      const fields = [
        'x',
        'y',
        'zone',
        'hp',
        'mp',
        'lvl',
        'xp',
        'gold',
        'version',
        'points',
        'power',
        'last_hit',
        'last_skill',
        'dead',
      ]
      await q(
        'UPDATE heroes SET ' +
          fields.map((k) => k + '=?').join(',') +
          ' WHERE id=?',
        [...fields.map((k) => h[k]), h.id],
      )
    }
    if (r.method === 'GET') await combat.step(q, h, mobs, types, now)
    return {
      h,
      story,
      stats: combat.stats(h, bag, items),
      types,
      regions,
      bag: bag.filter(s => s.slot < 48),
      vault: bag.filter(s => s.slot >= 48),
      items,
      quests,
      progress,
      mobs: mobs.filter((m) => world.spawns[m.spawn_id]?.[3] === h.zone),
      drops: drops.filter((d) => d.zone === h.zone),
      damage,
      loot,
      lootName,
      now,
    }
  }
  route('get', '/characters/:id', play)
  route('post', '/characters/:id/action', play)
}
