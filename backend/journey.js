const cards = require('./cards')
const world = require('../game-client/world.json')
const room = (x,y) => x >= 3200 ? 4 + Number(y >= 960) : Number(x >= 1600) + 2 * Number(y >= 960)
function free(map,x,y) {
  const [left,top,right,bottom] = map.bounds
  return x >= left && x <= right && y >= top && y <= bottom &&
    !map.blocks.some(([a,b,w,h]) => x > a-12 && x < a+w+12 && y > b-12 && y < b+h+12)
}
// Keep arrival points in their destination room with room to take a step.
function landing(map,point) {
  const [x,y] = point
  const target = room(x,y)
  for (let radius=0;radius<=192;radius+=8) {
    for (let a=x-radius;a<=x+radius;a+=8)
      for (let b=y-radius;b<=y+radius;b+=8) {
        if(Math.max(Math.abs(a-x),Math.abs(b-y))!==radius || room(a,b)!==target)continue
        if([[-20,-20],[20,-20],[-20,20],[20,20],[0,0]].every(([dx,dy])=>free(map,a+dx,b+dy)))
          return [a,b]
      }
  }
  throw new Error('No clear landing in '+map.name)
}
// Spawn identifiers are stable across saves. Only a fully cleared room can
// restart, so a defeated enemy cannot block progress to the next wave.
const plans=world.maps.map((map,z)=>Array.from({length:6},(_,n)=>{
  const ids=world.spawns.flatMap((s,id)=>s[3]===z&&room(...s)===n?[id]:[])
  if(!z)return [ids]
  if(n===5)return [[map.story.boss],ids.filter(id=>id!==map.story.boss)]
  if(z===1 && n===0)return [[0,1,2],[5,8,3],[4,6,7,9]]
  const cut=Math.ceil(ids.length/2)
  return [ids.slice(0,cut),ids.slice(cut)].filter(group=>group.length)
}))
function stage(h,j,n=room(h.x,h.y)){
  const z=h.zone, waves=plans[z][n]
  const boss=n===5
  const special=n===3||n===4
  const count=boss?1:waves.length
  const all=boss?waves[0]:waves.flat()
  let wave=0
  while(wave<count&&waves[wave].every(id=>j.kills.includes(id)))wave++
  const active=wave===count?[]:waves[wave].filter(id=>!j.kills.includes(id))
  const prize=!!(special&&wave===count&&!j.shrines?.[z])
  return {n,special,boss,wave:Math.min(count,wave+1),waves:count,active,
    done:wave===count,total:all.length,remaining:all.filter(i=>!j.kills.includes(i)).length,
    respawnAt:wave===count&&!prize ? j.respawns?.[10*z+n]||0 : 0,
    prize,choice:j.shrines?.[z]||0}
}
// Deadlines use the same clock as skills. Waiting for a shrine choice or
// choosing a card never costs the player time to collect drops.
function scheduleRespawn(h,j,arena,now){
  if(!arena?.done||arena.prize||arena.respawnAt)return
  j.respawns??={}
  j.respawns[10*h.zone+arena.n]=now+(arena.boss?world.timing.bossRespawn:world.timing.roomRespawn)
}
function respawnDue(h,arena,now){
  // Old cleared saves have no timer. Reopen them on the first visit.
  return !!(h.zone&&h.hp>0&&!h.dead&&arena?.done&&!arena.prize&&now>=arena.respawnAt)
}
function resetRoom(h,j,arena){
  const key=10*h.zone+arena.n
  const ids=plans[h.zone][arena.n].flat()
  j.cleared??=[]
  if(!j.cleared.includes(key))j.cleared.push(key)
  j.kills=j.kills.filter(id=>!ids.includes(id))
  if(j.respawns)delete j.respawns[key]
  return ids
}
function progress(h,j) {
  const kills = [0,0,0,0,0,0]
  for (const id of j.kills) {
    if(!world.spawns[id])continue
    const [x,y,,zone] = world.spawns[id]
    if (zone === h.zone) kills[room(x,y)]++
  }
  const won = j.wins.includes(h.zone)
  const earned = Math.min(6, Math.floor(h.lvl/2) + j.wins.length + Number(j.branches.length > 0))
  const complete=kills.map((k,n)=>!!(h.zone&&(stage(h,j,n).done||j.cleared?.includes(10*h.zone+n))))
  const open=[true,won||complete[0],won||complete[0],won||complete[1]||complete[2],won||complete[1],won||complete[3]||complete[4]]
  return { ...cards.draft(h,j), kills, won, cores:earned-j.perks.reduce((a,b)=>a+b,0),
    perks:j.perks, open,complete,shrines:j.shrines||{},
    arena:h.zone?stage(h,j):null }
}
function record(j,id,z) {
  if (!j.kills.includes(id)) j.kills.push(id)
  if (world.maps[z].story.boss === id && !j.wins.includes(z)) j.wins.push(z)
  const n=room(...world.spawns[id])
  j.cleared??=[]
  if(stage({zone:z},j,n).done&&!j.cleared.includes(10*z+n))j.cleared.push(10*z+n)
  if ([1,2].every(r=>j.cleared.includes(10*z+r))&&!j.branches.includes(z)) j.branches.push(z)
}
function scale(zone,x,y,boss) {
  if(!zone)return 1
  return boss ? 1.9 + zone*.14 : [1.1,1.23,1.25,1.38,1.4,1.45][room(x,y)]
}
module.exports={landing,free,room,progress,record,scale,plans,stage,scheduleRespawn,respawnDue,resetRoom}
