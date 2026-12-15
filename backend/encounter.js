const { randomInt } = require('node:crypto')
const world = require('../game-client/world.json')
const { room } = require('./journey')
const { clear } = require('./combat')

// Geometry, timestamps and the single-use prompt live in the character's journey.
function pattern(zone, turn, h, boss, angry) {
  const x=Math.round(h.x), y=Math.round(h.y), a=Math.round(boss.x), b=Math.round(boss.y)
  const disk=(u,v,r,inner=0)=>[0,u,v,r,inner]
  const box=(u,v,w,d)=>[1,u,v,w,d]
  const row=box(x-300,y-43,600,86), col=box(x-43,y-300,86,600)
  const kinds=[
    ['Sóng chấn động', [disk(a,b,285,85)]],
    ['Nanh trăng', [disk(x,y,103)]],
    ['Mưa tinh thể', [disk(x,y,76),disk(x+128,y-75,66),disk(x-128,y+75,66)]],
    ['Xiềng ngục', [row,col]],
    ['Ấn bóng tối', [disk(x,y,69),disk(x,y,260,164)]],
    ['Hơi thở rồng', [turn%2?row:col,disk(x,y,96)]],
  ]
  const [name,areas]=kinds[turn%3===2?0:zone]
  if(angry && turn%3!==2)areas.push(disk(a,b,75))
  return {name,areas}
}
function inside([type,a,b,w,d],x,y) {
  if(type===1)return x>=a && x<=a+w && y>=b && y<=b+d
  const dist=Math.hypot(x-a,y-b)
  return dist<=w && dist>=d
}
function close(h,boss) {
  return boss && boss.hp>0 && room(h.x,h.y)===5 &&
    Math.hypot(h.x-boss.x,h.y-boss.y)<=530 &&
    clear(world.maps[h.zone],h.x,h.y,boss.x,boss.y)
}
function advance(h,j,boss,stats,now){
  let event=''
  const map=world.maps[h.zone]
  function suffer(raw,name){
    if(now-j.dash<world.timing.immune || now-h.last_hit<520)return
    const amount=Math.max(2,Math.round(raw*44/(44+stats.defense)))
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
      if(cast.areas.some(area=>inside(area,h.x,h.y)))suffer(cast.power,cast.name)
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
      power:14+h.zone*4+(rage?4:0)}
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
