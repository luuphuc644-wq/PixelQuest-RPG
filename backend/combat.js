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
  const [, , attack, defense, speed, crit] = world.classes.find(
    (c) => c[0] === h.role_name,
  )
  const gear = (slot) =>
    items.find((i) => i.id === bag.find((s) => s.slot === slot)?.item)?.bonus ||
    0
  const has = id => h.cards?.includes(id)
  const held=bag.find(s=>s.slot===40)
  const usable=held&&items.find(i=>i.id===held.item)?.compatible!==false
  const profile=weapon(usable?held.item:null,h.role_name)
  if(has(8))profile.range+=55
  if(has(9))profile.delay=Math.round(profile.delay*.88)
  const armor=items.find(i=>i.id===bag.find(s=>s.slot===41)?.item)?.mods||{}
  return {
    ...profile, maxHp:maxHp(h), skillRange:world.abilities[world.classes.findIndex(c=>c[0]===h.role_name)][0].range,armor,
    dashDelay:world.timing.dash-(has(15)?300:0),
    attack:
      14 +
      h.lvl * 2 +
      h.power + 2*h.perks[0] +
      attack +
      (usable?gear(40)+(held.rank||0)*require('./loot').forgeStep:0) +
      gear(46) +
      gear(47) +
      (h.talents & 1 ? 4 : 0),
    defense:
      defense + h.perks[1] + (h.shrines?.[2]===2?3:0) + (has(10)?4:0) + (has(cards.GUARD) && h.hp < .4*maxHp(h) ? 6 : 0) +
      gear(41) +
      gear(42) +
      gear(43) +
      gear(45) +
      (h.talents & 2 ? 3 : 0),
    speed: speed + 6*h.perks[2] + gear(44) + (armor.speed||0) + (has(cards.HASTE) ? 16 : 0)+(h.shrines?.[3]===2?14:0),
    crit: Math.min(58,crit + (has(14)?9:0) + (has(cards.FOCUS) ? 6 : 0) + (h.talents & 4 ? 15 : 0)+(h.shrines?.[4]===2?5:0)),
    cost: (h.talents & 8 ? 7 : 12) - (has(cards.FLOW) ? 2 : 0) - (has(12)?3:0),
    multiplier: h.talents & 16 ? 4 : 3,
  }
}
// Only the active wave moves. The journey owns the timer for the entire room.
async function step(q,h,mobs,types,now,reset=false,j) {
  const map=world.maps[h.zone]
  const stage=h.zone?journey.stage(h,j):null
  const active=stage?[...stage.active]:[map.story.dummy]
  if(stage?.boss&&!stage.done){
    const boss=mobs.find(m=>m.spawn_id===map.story.boss)
    const maxhp=types[world.spawns[map.story.boss][2]].hp*journey.scale(h.zone,0,0,true)
    if(boss?.hp>0&&boss.hp<=maxhp*.55)
      active.push(...journey.plans[h.zone][5][1].filter(id=>!j.kills.includes(id)))
  }
  for (const m of mobs)m.active=false
  if(!active.length)return
  const positions=await q('SELECT * FROM positions WHERE hero=?',[h.id])
  const rows=[],moved=[]
  let route
  const safe=stage?.n===0 && !j.wake && h.x<307
  if(!safe&&stage)j.wake=true
  for (const i of active) {
    const [sx,sy,t]=world.spawns[i]
    const boss=i===map.story.boss
    const maxhp=Math.round(types[t].hp*journey.scale(h.zone,sx,sy,boss))
    const p=positions.find(v=>v.spawn_id===i)
    let m=mobs.find(v=>v.spawn_id===i)
    if(!m){m={spawn_id:i,hp:maxhp};mobs.push(m)}
    Object.assign(m,{active:true,maxhp,revive:0,hp:Math.min(maxhp,m.hp||maxhp)})
    if (!h.zone){Object.assign(m,{x:sx,y:sy,hp:1});continue}
    const fresh=reset||!p||!journey.free(map,p.x,p.y)||journey.room(p.x,p.y)!==stage.n||now-p.updated>30000
    m.x=fresh?sx:p.x;m.y=fresh?sy:p.y
    const slow=j.slow?.[i]>now
    m.slow=!!slow
    if(!fresh&&!safe&&!h.dead&&!(j.grace>now)&&!j.attacks?.[i]?.cast&&!(boss&&j.duel?.cast)){
      const direct=clear(map,m.x,m.y,h.x,h.y)
      const ranged=[1,3,12,13,14,15].includes(t)
      const target=direct?h:(route??=require('./navigation').navigation(map,h,clear))(m)
      const reach=!direct?0:boss?95:ranged?185:27
      let dx=target.x-m.x,dy=target.y-m.y
      let len=Math.hypot(dx,dy)
      if(direct&&len<=reach){dx=dy=0}
      else if(len>0){dx/=len;dy/=len}
      for(const other of moved){
        const d=Math.hypot(other.x-m.x,other.y-m.y)
        if(d>0&&d<45){
          dx-=(other.x-m.x)/d*(1-d/45)*1.7
          dy-=(other.y-m.y)/d*(1-d/45)*1.7
        }
      }
      const speed=types[t].speed*(slow?.42:1)*(boss&&m.hp*2<maxhp?1.35:1)
      const travel=Math.min(.5,Math.max(0,now-p.updated)/1000)*speed/Math.max(1,Math.hypot(dx,dy))
      const ax=m.x+dx*travel,ay=m.y+dy*travel
      if(journey.free(map,ax,m.y))m.x=ax
      if(journey.free(map,m.x,ay))m.y=ay
    }
    moved.push(m)
    rows.push(h.id,i,m.x,m.y,now)
  }
  if(rows.length)await q('REPLACE INTO positions VALUES '+Array(rows.length/5).fill('(?,?,?,?,?)').join(','),rows)
}
module.exports={clear,stats,step}
