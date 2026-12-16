const { randomInt } = require('node:crypto')
const world = require('../game-client/world.json')
const { room } = require('./journey')
const { clear } = require('./combat')

const {pattern,attack,inside}=require('./patterns')
function close(h,boss) {
  return boss && boss.hp>0 && room(h.x,h.y)===5 &&
    Math.hypot(h.x-boss.x,h.y-boss.y)<=530 &&
    clear(world.maps[h.zone],h.x,h.y,boss.x,boss.y)
}
function advance(h,j,boss,stats,now,mobs=[],types=[]){
  let event=''
  const map=world.maps[h.zone]
  function suffer(raw,name,element=['','','frost','physical','shadow','fire'][h.zone]){
    if(now-j.dash<world.timing.immune || j.evade>now || now-h.last_hit<520)return
    const resist=stats.armor?.[element]||0
    const amount=Math.max(2,Math.round(raw*44/(44+stats.defense)*(1-resist/100)*(j.guard>now?.55:1)))
    h.hp=Math.max(0,h.hp-amount)
    h.dead=Number(h.hp===0)
    h.last_hit=now
    event=name+'   -'+amount+' máu'
  }
  if(!h.dead)for(const [x,y,offset] of map.traps||[]){
    const time=(now+offset)%3800
    if(time>=3000&&Math.hypot(h.x-x,h.y-y)<=50 && now-(j.trapAt||0)>=850){
      j.trapAt=now
      suffer(9+h.zone*2,world.trapNames[h.zone])
    }
  }
  j.attacks??={}
  // Limit simultaneous casts so that a path out of the danger zones remains readable.
  const leaders=mobs.filter(m=>m.active&&m.hp>0&&m.spawn_id!==map.story.boss)
  for(const key of Object.keys(j.attacks))if(!leaders.some(m=>m.spawn_id===Number(key)))delete j.attacks[key]
  let booked=Object.values(j.attacks).filter(a=>a.cast).length
  for(const m of leaders){
    if(h.dead)break
    const id=m.spawn_id,t=world.spawns[id][2]
    const intent=j.attacks[id]??={next:now+330+(id%4)*125}
    if(intent.flash?.until<=now)delete intent.flash
    if(intent.cast&&intent.cast.at<=now){
      const spell=intent.cast
      const valid=now-spell.at<1000
      if(valid&&spell.areas.some(area=>inside(area,h.x,h.y))&&clear(map,m.x,m.y,h.x,h.y))
        suffer(types[t].damage,spell.name,spell.element)
      if(valid)intent.flash={...spell,until:now+360}
      delete intent.cast
      intent.next=now+1290+(id%5)*130+(m.slow?750:0)
    }
    if(!intent.cast&&now>=intent.next&&now>=(j.grace||0)&&booked<2&&(j.wake||room(h.x,h.y)!==0)){
      const spell=attack(t,m,h)
      if(!spell||Math.hypot(m.x-h.x,m.y-h.y)>spell.reach||!clear(map,m.x,m.y,h.x,h.y))continue
      intent.cast={...spell,at:now+spell.duration,origin:[Math.round(m.x),Math.round(m.y)]}
      booked++
    }
  }
  let duel=j.duel
  if(!boss || !boss.hp || h.dead || room(h.x,h.y)!==5 || duel?.zone!==h.zone){
    delete j.duel
    duel=null
  }
  if(!duel && !h.dead && close(h,boss)){
    duel=j.duel={zone:h.zone,turn:0,next:now}
  }
  if(!duel)return event
  if(duel.cast && now>=duel.cast.at){
    const cast=duel.cast
    delete duel.cast
    // Never deliver a stale attack on reconnect.
    if(now-cast.at<1200){
      if(cast.areas.some(area=>inside(area,h.x,h.y)))suffer(cast.power,cast.name,cast.element)
      duel.flash={...cast,until:now+420}
      if(!h.dead&&close(h,boss))duel.prompt={key:randomInt(4),until:now+1550}
    }
    duel.next=now+(boss.hp*2<=boss.maxhp?2150:2950)
  }
  if(duel.prompt && (now>duel.prompt.until || !close(h,boss)))delete duel.prompt
  if(duel.flash && now>duel.flash.until)delete duel.flash
  if(!h.dead&&!duel.cast && now>=duel.next && close(h,boss)){
    const rage=boss.hp*2<=boss.maxhp
    const duration=rage?1150:1500
    duel.cast={...pattern(h.zone,duel.turn++,h,boss,rage),at:now+duration,duration,
      origin:[Math.round(boss.x),Math.round(boss.y)],power:14+h.zone*4+(rage?4:0)}
  }
  if(h.dead)delete j.duel
  return event
}
function counter(h,j,boss,key,now,check) {
  const prompt=j.duel?.prompt
  check(prompt&&j.duel.zone===h.zone&&now<=prompt.until&&close(h,boss),'Đã hết cơ hội phản công')
  delete j.duel.prompt
  if(prompt.key!==key)return 0
  const burst=Math.ceil(boss.maxhp*.16)
  return boss.hp<=boss.maxhp*.20?boss.hp:Math.min(burst,boss.hp)
}
module.exports={advance,counter,inside,pattern}
