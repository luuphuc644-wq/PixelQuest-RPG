const journey = require('./journey')
const cards = require('./cards')
const {maxHp,technique,manaOnHit}=require('./loadout')
const encounter = require('./encounter')
const abilities = require('./abilities')
const combat = require('./combat')
const { rollDrop, enrich, forge, forgeStep, maxRank, weaponId } = require('./loot')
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
    const [savedRun] = await q('SELECT data FROM journey WHERE hero=?',[h.id])
    const j = savedRun ? JSON.parse(savedRun.data) :
      { kills:[], wins:[], branches:[], perks:[0,0,0], dash:0, cast:0 }
    h.perks = j.perks
    j.cards ??= []
    h.cards = j.cards
    j.shrines??={}
    h.shrines=j.shrines
    // Keep routes earned under the older two-defeats rule, including saves mid-room.
    if(!j.cleared){
      j.cleared=[]
      for(let zone=1;zone<=5;zone++)for(let n=0;n<5;n++){
        const group=journey.plans[zone][n].flat()
        if(group.filter(id=>j.kills.includes(id)).length>=2)j.cleared.push(10*zone+n)
      }
    }
    const items = await q(
      'SELECT i.*,COALESCE(o.available,0) AS available FROM items i LEFT JOIN offers o ON o.item=i.id ORDER BY i.id',
    )
    for (const i of items) enrich(i,h.role_name)
    const types = await q('SELECT * FROM monsters ORDER BY id')
    const regions = await q('SELECT * FROM regions ORDER BY id')
    const quests = await q('SELECT * FROM quests ORDER BY id')
    const bag = await q(
      'SELECT slot,item,qty FROM bag WHERE hero=? ORDER BY slot',
      [h.id],
    )
    for(const stack of bag) stack.rank=j.ranks?.[stack.slot]||0
    const progress = await q('SELECT * FROM progress WHERE hero=?', [h.id])
    const [story = { chapter: 0, stage: 0 }] = await q(
      'SELECT chapter,stage FROM campaign WHERE hero=?', [h.id],
    )
    if(!savedRun){
      // Migrate characters who already turned in a chapter before rooms existed.
      for(let z=1;z<story.chapter;z++)j.wins.push(z)
      if(h.victory&&!j.wins.includes(5))j.wins.push(5)
    }
    j.usedDraws=cards.spent(h,j)
    const progressAtStart = journey.progress(h,j)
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
    let event='', lootName = '',
      dirty = false,
      damage = 0,
      loot = 0
    function add(id, n = 1, start = 0, rank = 0) {
      dirty = true
      while (n > 0) {
        let s = bag.find((s) => s.slot >= start && s.slot < start + 40 && s.item === id && s.rank===rank && s.qty < 99)
        if (!s) {
          let slot = start
          while (at(slot)) slot++
          check(slot < start + 40, start ? 'Vault full' : 'Bag full')
          s = { slot, item: id, qty: 0, rank }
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
        h.hp = maxHp(h)
        h.mp = 60
        h.points += 2
      }
    }
    const { op, id } = b
    const real=Date.now()
    // A draft freezes the simulation, including projectiles, enemy casts and cooldowns.
    j.pausedMs??=0
    const picking=op==='card'||op==='keepCards'||op==='shrine'
    if(j.pauseAt&&r.method==='POST'&&(!picking||op==='shrine')){
      j.pausedMs+=Math.max(0,real-j.pauseAt)
      delete j.pauseAt
    }
    const now=(j.pauseAt||real)-j.pausedMs
    j.casts??=[j.cast||0,0,0]
    const impacts=[]
    const stats = combat.stats(h, bag, items)
    let respawned=false
    function clearCombat(grace=950){
      delete j.duel
      delete j.attacks
      delete j.slow
      delete j.wake
      j.grace=now+grace
    }
    // Both Y and automatic respawn run under the hero row lock. Recreate just
    // this room, including boss escorts, leaving loot and route unlocks intact.
    async function restartRoom(arena,automatic){
      const ids=journey.resetRoom(h,j,arena)
      const scope=' WHERE hero=? AND spawn_id IN ('+ids.map(()=>'?').join(',')+')'
      await q('DELETE FROM encounters'+scope,[h.id,...ids])
      await q('DELETE FROM positions'+scope,[h.id,...ids])
      for(let i=mobs.length-1;i>=0;i--)if(ids.includes(mobs[i].spawn_id))mobs.splice(i,1)
      clearCombat(automatic?1500:950)
      await combat.step(q,h,mobs,types,now,true,j)
      respawned=automatic
    }
    if (r.method === 'POST') {
      check(int.parse(b.version) === h.version, 'Reload hero', 409)
      const fallen = h.dead || h.hp <= 0
      check(!fallen || op === 'respawn', 'Respawn first')
      const map = world.maps[h.zone]
      // Reviving cannot depend on a collision check in the room we just left.
      const revive = op === 'respawn'
      const x = revive ? h.x : int.parse(b.x),
        y = revive ? h.y : int.parse(b.y),
        near = (p, d) => Math.hypot(x - p[0], y - p[1]) <= d
      check(revive || op==='rescue' || journey.free(map,x,y),'Blocked position')
      const chamber = journey.room(h.x,h.y)
      check(!h.zone || op==='rescue' || journey.room(x,y)===chamber,'Hãy dùng lối nối giữa hai khu')
      h.x=x
      h.y=y
      if (op === 'buy' || op === 'sell')
        check(h.zone === 0 && near(map[op], 108),
          op === 'buy' ? 'Đến gặp An để mua đồ' : 'Đến gặp Bình để bán đồ')
      if (['accept', 'claim', 'heal'].includes(op))
        check(!h.zone && near(map.npc, 110), 'Visit the keeper')
      if(op!=='rescue' && !revive) await combat.step(q,h,mobs,types,now,false,j)
      if (op === 'rescue') {
        ;[h.x,h.y]=journey.landing(map,map.entry)
        await combat.step(q,h,mobs,types,now,true,j)
      } else if(op==='shrine'){
        check(progressAtStart.arena?.prize && (id===1||id===2),'Đã nhận hoặc chưa mở phần thưởng')
        if(id===1)add(weaponId(h.role_name,h.zone+1,true))
        j.shrines[h.zone]=id
      } else if(op==='replay'){
        check(h.zone&&progressAtStart.arena.done,'Hãy dọn hết đợt quái trước')
        check(!progressAtStart.arena.prize,'Chọn phần thưởng trước khi đánh lại')
        await restartRoom(progressAtStart.arena,false)
      } else if (op === 'passage') {
        const link = world.links[int.parse(id)]
        check(h.zone && link && link.slice(0,2).includes(chamber),'Sai lối đi')
        const reverse = link[1]===chamber
        check(near(link.slice(reverse?4:2),88),'Đến gần lối đi')
        const dest = link[reverse?0:1]
        if(id===7)check(progressAtStart.won,'Đường tắt mở sau khi hạ trùm')
        check(progressAtStart.open[dest],'Dọn hết các đợt quái để mở đường')
        check(reverse || id===7 || progressAtStart.arena.done || progressAtStart.complete[chamber] || progressAtStart.won,'Chưa dọn xong ải này')
        check(!progressAtStart.arena.prize,'Hãy chọn phần thưởng của ải')
        const arrival=world.landings[id].slice(reverse?0:2,reverse?2:4)
        ;[h.x,h.y]=journey.landing(map,arrival)
        await combat.step(q,h,mobs,types,now,true,j)
      } else if(op==='core'){
        check(Number.isInteger(id)&&id>=0&&id<3&&progressAtStart.cores>0&&j.perks[id]<3,'Đã hết lõi hoặc đạt giới hạn')
        j.perks[id]++
      } else if(op==='card'||op==='keepCards'){
        cards.choose(h,j,id,b.slot,op==='keepCards',check)
      } else if(op==='dash'){
        check(now-j.dash>=stats.dashDelay,'Cooling down')
        j.dash=now
      } else if (op === 'storyStart' || op === 'storyClaim') {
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
        check(!forward || progressAtStart.won,'Hãy hạ trùm vùng này trước')
        check(forward || near(map.gate, 88), 'Move to gate')
        const dest = !h.zone ? 1 : h.zone + (forward ? 1 : -1)
        check(dest < h.zone || regions[dest]?.open_flag, 'Region closed')
        const nextMap=world.maps[dest]
        const point=nextMap.entry
        ;[h.x,h.y]=journey.landing(nextMap,point)
        h.zone=dest
        await combat.step(q, h, mobs, types, now, true,j)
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
        h.hp = maxHp(h)
        h.mp = 60
      } else if (op === 'respawn') {
        check(fallen, 'Nhân vật vẫn còn sống')
        const [sx,sy] = journey.landing(world.maps[0],[400,352])
        Object.assign(h, {
          dead: 0,
          hp: maxHp(h),
          mp: 60,
          x: sx,
          y: sy,
          last_hit: 0,
          last_skill: 0,
          zone: 0,
        })
        Object.assign(j,{dash:0,cast:0,casts:[0,0,0]})
        await combat.step(q,h,mobs,types,now,true,j)
      } else if (op === 'power') {
        check(h.points > 0, 'No points')
        h.points--
        h.power++
      } else if (op === 'sweep') {
        check(progressAtStart.arena?.done,'Dọn xong ải để nhặt cả phòng')
        const ground=drops.filter(d=>d.zone===h.zone&&journey.room(d.x,d.y)===chamber)
        check(ground.length,'Không có đồ trong ải')
        for(const d of ground){
          add(d.item)
          await q('DELETE FROM drops WHERE id=? AND hero=?',[d.id,h.id])
          drops.splice(drops.indexOf(d),1)
        }
        lootName=ground.length+' vật phẩm'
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
      } else if(op==='forge'){
        const source=at(int.parse(b.slot))
        check(source && (source.slot<40||source.slot>=48) && item(source.item)?.kind==='weapon','Chọn vũ khí chưa trang bị')
        const rank=forge(bag,source,remove,add,check)
        await q('INSERT INTO history(actor,action,detail) VALUES(?,?,?)',[u.id,'forge',h.name+' #'+source.item+' +'+rank])
      } else if (op === 'deposit' || op === 'withdraw') {
        const source = at(int.parse(b.slot))
        const start = op === 'deposit' ? 0 : 48
        check(source && source.slot >= start && source.slot < start + 40, 'Invalid storage slot')
        add(source.item, source.qty, start === 0 ? 48 : 0,source.rank)
        remove(source, source.qty)
      } else if (op === 'sort') {
        const contents = bag
          .filter((s) => s.slot < 40)
          .sort((a, b) => a.item - b.item)
        for (const s of contents) bag.splice(bag.indexOf(s), 1)
        for (const s of contents) add(s.item, s.qty,0,s.rank)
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
      } else if (['hit', 'skill', 'hurt','counter'].includes(op)) {
        if(h.zone)j.wake=true
        const counter=op==='counter'
        if(counter)check(id===map.story.boss,'Sai mục tiêu')
        const spawn = world.spawns[int.parse(id)]
        check(spawn && h.zone === spawn[3], 'Outside encounter')
        const { hp, damage: atk } = types[spawn[2]]
        const spellIndex=op==='skill'?int.parse(b.spell??0):0
        const spell=abilities.list(h,stats)[spellIndex]
        check(spell && (op!=='skill'||h.lvl>=spell.level),'Kỹ năng chưa mở khóa')
        let m = mobs.find((v) => v.spawn_id === id)
        check(m?.active,'Mục tiêu không còn trong đợt này')
        check(
          m && near([m.x, m.y], op === 'hurt' ? 42 : counter ? 530 : op==='skill' ? spell.range : stats.range),
          'Out of range',
        )
        check(combat.clear(map, x, y, m.x, m.y), 'Path blocked')
        check(m.revive <= now, 'Enemy defeated')
        if (!m.hp) m.hp = m.maxhp
        const training = id === map.story.dummy
        if (op === 'hurt') {
          check(!training, 'The dummy cannot attack')
          check(now-j.dash>=world.timing.immune&&!(j.evade>now),'Evaded')
          check(now - h.last_hit >= 700, 'Evaded')
          h.last_hit = now
          const base=atk*(id===map.story.boss?1:m.maxhp/hp)
          const rage=id===map.story.boss&&m.hp<m.maxhp/2?4:0
          h.hp=Math.max(0,h.hp-Math.max(2,Math.round((base+rage)*32/(32+stats.defense*1.8)*(j.guard>now?.55:1))))
          h.dead = Number(!h.hp)
        } else {
          if(!counter)check(now-h.last_skill >= (op==='skill'?300:stats.delay-65), 'Cooling down')
          const skill = op === 'skill'
          if (skill) {
            check(
              (training || h.mp >= spell.cost) && now - j.casts[spellIndex] >= spell.cooldown,
              'Need mana or cooldown',
            )
            j.casts[spellIndex]=now
            j.cast=j.casts[0]
            if (!training) h.mp -= spell.cost
          }
          if(!counter) h.last_skill=now
          const area=counter||training?null:skill?spell:abilities.shape(stats)
          const hits=abilities.targets(h,m,mobs.filter(v=>world.spawns[v.spawn_id][3]===h.zone&&v.revive<=now),
            area,(a,b)=>combat.clear(map,a.x,a.y,b.x,b.y))
          const dist=Math.hypot(m.x-h.x,m.y-h.y)
          const stance=counter?1:technique(h,j,dist,now)*(j.cards.includes(11)&&dist<=130?1.14:1)
          if(skill&&!training)abilities.apply(h,j,spellIndex,hits,now)
          if(!counter&&!training&&!skill)h.mp=Math.min(60,h.mp+manaOnHit(h)+(j.shrines[1]===2?2:0))
          for(const [i,m] of hits.entries()){
          const id=m.spawn_id, spawn=world.spawns[id],{gold,xp}=types[spawn[2]]
          const low=m.hp*2<m.maxhp
          const bonus=skill?(spellIndex===2&&low?(h.role_name==='Archer'?1.3:h.role_name==='Assassin'?1.4:1):1):
            abilities.modifier(stats.effect,world.families[spawn[2]],m)
          const amount=counter ? encounter.counter(h,j,m,b.slot,now,check) : Math.round(
            stats.attack * Math.min(1.5,cards.damageFactor(j,m,skill,now)*stance) *
            (skill ? spell.factor*stats.multiplier/3 : stats.scale) * bonus *
            (i===0?1:skill?.78:.62) * (Math.random() * 100 < stats.crit ? 1.65 : 1))
          damage+=amount
          impacts.push({id,x:Math.round(m.x),y:Math.round(m.y),damage:amount})
          if (training) {
            if (story.chapter === 0 && story.stage === 1) await saveStory(2)
          } else {
            m.hp = Math.max(0, m.hp - amount)
            cards.recover(h,skill&&i===0,m.hp===0)
          }
          if (!m.hp) {
            journey.record(j,id,h.zone)
            m.revive = now
            if (story.chapter === h.zone && story.stage === 1 && id === map.story.boss)
              await saveStory(2)
            loot += gold
            reward(xp, gold)
            if (spawn[2] === 6 && !h.victory) {
              h.victory = 1
              await q('UPDATE profiles SET victory=1 WHERE hero=?', [h.id])
            }
            const itemId = rollDrop(h.zone, id === map.story.boss, Math.random(), h.role_name)
            if (drops.length < 40) {
              lootName = item(itemId).name
              const [px,py]=journey.free(map,Math.round(m.x),Math.round(m.y))?[Math.round(m.x),Math.round(m.y)]:[x,y]
              const drop = await q(
                'INSERT INTO drops(hero,item,x,y) VALUES(?,?,?,?)',
                [h.id, itemId, px, py],
              )
              await q('INSERT INTO loot_zones VALUES(?,?)', [
                drop.insertId,
                h.zone,
              ])
              drops.push({ id: drop.insertId, item: itemId, x:px, y:py, zone: h.zone })
            }else if(bag.filter(s=>s.slot<40).length<40||bag.some(s=>s.slot<40&&s.item===itemId&&!s.rank&&s.qty<99)){
              add(itemId)
              lootName=item(itemId).name
            }else{
              const sale=Math.floor(item(itemId).price/2)
              reward(0,sale)
              loot+=sale
              lootName='Đầy túi, đổi thành vàng'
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
          check(i.compatible!==false,'Vũ khí không dành cho lớp này')
          check(
            i.available && !i.special && i.kind !== 'material' && h.gold >= i.price * n,
            'Not enough gold',
          )
          h.gold -= i.price * n
          add(i.id, n)
        } else if (op === 'unequip') {
          check(s.slot >= 40 && s.slot < 48)
          remove(s)
          add(i.id,1,0,s.rank)
        } else {
          check(s.slot < 40)
          if (op === 'sell' || op === 'discard') {
            remove(s, n)
            if (op === 'sell') h.gold += Math.floor(i.price / 2) * n
          } else if (op === 'use') {
            if (i.kind === 'potion') {
              check(h.hp < maxHp(h), 'HP full')
              h.hp = Math.min(maxHp(h), h.hp + i.bonus)
              remove(s)
            } else if (i.kind === 'mana') {
              check(h.mp < 60, 'Mana full')
              h.mp = Math.min(60, h.mp + i.bonus)
              remove(s)
            } else {
              check(world.slots.includes(i.kind), 'Cannot equip')
              check(i.compatible!==false,'Vũ khí không dành cho lớp này')
              check(h.lvl >= i.tier, 'Requires level ' + i.tier)
              const slot = 40 + world.slots.indexOf(i.kind),
                old = at(slot)
              remove(s)
              if (old) {
                remove(old)
                add(old.item,1,0,old.rank)
              }
              bag.push({ item: i.id, slot, qty: 1, rank:s.rank })
            }
          } else if (op === 'move' || op === 'split') {
            const to = int.parse(b.to)
            check(to < 40 && to !== s.slot)
            const dest = at(to)
            if (op === 'split') {
              check(!dest && n < s.qty)
              s.qty -= n
              bag.push({ slot: to, item: i.id, qty: n, rank:s.rank })
            } else if (dest?.item === i.id && dest.rank===s.rank) {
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
      const transition=['rescue','passage','portal','respawn','replay'].includes(op)
      const current=h.zone?journey.stage(h,j):null
      const changedWave=current && (progressAtStart.arena?.wave!==current.wave || progressAtStart.arena?.done!==current.done)
      if(changedWave&&!transition){
        clearCombat()
        await combat.step(q,h,mobs,types,now,true,j)
        if(current.done){
          h.hp=Math.min(maxHp(h),h.hp+Math.ceil(maxHp(h)*.18))
          h.mp=Math.min(60,h.mp+15)
          journey.scheduleRespawn(h,j,current,now)
        }
      }else if(op==='shrine'){
        journey.scheduleRespawn(h,j,current,now)
      }else if(!picking&&journey.respawnDue(h,current,now)){
        await restartRoom(current,true)
      }else if(transition){
        if(op!=='replay')clearCombat()
      }else if(h.zone&&!picking&&!current.done){
        const boss=mobs.find(m=>m.spawn_id===map.story.boss)
        event=encounter.advance(h,j,boss,stats,now,mobs,types)
      }
      if (dirty) {
        j.ranks=Object.fromEntries(bag.filter(s=>s.rank>0).map(s=>[s.slot,s.rank]))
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
      if((picking&&op!=='shrine')||current?.prize||cards.draft(h,j).draws>progressAtStart.draws)j.pauseAt??=real
      if (!savedRun || savedRun.data !== JSON.stringify(j))
        await q('REPLACE INTO journey(hero,data) VALUES(?,?)',[h.id,JSON.stringify(j)])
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
    if (r.method === 'GET') {
      const map=world.maps[h.zone]
      if(!journey.free(map,h.x,h.y) || (h.zone && !progressAtStart.open[journey.room(h.x,h.y)])){
        ;[h.x,h.y]=map.entry
        await q('UPDATE heroes SET x=?,y=?,version=version+1 WHERE id=?',[h.x,h.y,h.id])
        h.version++
      }
      const arena=h.zone?journey.stage(h,j):null
      if(journey.respawnDue(h,arena,now)){
        await restartRoom(arena,true)
        await q('REPLACE INTO journey(hero,data) VALUES(?,?)',[h.id,JSON.stringify(j)])
        await q('UPDATE heroes SET version=version+1 WHERE id=?',[h.id])
        h.version++
      }else await combat.step(q,h,mobs,types,now,false,j)
    }
    // The desktop/web client already has the catalog during a fight. Omit it
    // only for clients explicitly asking for a compact combat response.
    const compact=b.compact===true&&['hit','skill','tick','dash','counter'].includes(op)
    const finalStats=combat.stats(h,bag,items)
    const spells=abilities.list(h,finalStats).map((s,i)=>({...s,left:Math.max(0,j.casts[i]+s.cooldown-now)}))
    return {
      spells,impacts,respawned,
      h,
      forge:{step:forgeStep,maxRank},
      story,
      journey:{...journey.progress(h,j),castLeft:Math.max(0,j.cast+world.timing.skill-now),
        specialItem:h.zone?weaponId(h.role_name,h.zone+1,true):0,
        attackLeft:Math.max(0,h.last_skill+finalStats.delay-now),
        dashLeft:Math.max(0,j.dash+finalStats.dashDelay-now),
        guardLeft:Math.max(0,(j.guard||0)-now),evadeLeft:Math.max(0,(j.evade||0)-now)},
      stats: finalStats,
      ...(compact?{compact:true}:{types,regions,items,quests}),
      bag: bag.filter(s => s.slot < 48),
      vault: bag.filter(s => s.slot >= 48),
      progress,
      mobs: mobs.filter((m) => m.active && m.hp>0 && world.spawns[m.spawn_id]?.[3] === h.zone),
      drops: drops.filter((d) => d.zone === h.zone),
      damage,
      loot,
      lootName,
      event,
      assaults:j.attacks||{},
      duel:j.duel?.zone===h.zone?j.duel:null,
      now,
    }
  }
  route('get', '/characters/:id', play)
  route('post', '/characters/:id/action', play)
}
