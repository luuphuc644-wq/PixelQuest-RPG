const assert=require('node:assert/strict')
const {advance,counter,inside,pattern}=require('./encounter')
const {stats}=require('./combat')
const world=require('../game-client/world.json')
const boss={hp:500,maxhp:500,x:4160,y:1440}
const names=new Set()
const {technique,manaOnHit}=require('./loadout')
assert.equal(technique({role_name:'Archer'},{},220,500),1.12)
assert.equal(technique({role_name:'Warrior'},{},90,500),1.10)
const chain={dash:15000}
assert.equal(technique({role_name:'Assassin'},chain,15,15100),1.25)
assert.equal(technique({role_name:'Assassin'},chain,15,15101),1)
assert.equal(manaOnHit({role_name:'Mage'}),3)
for(let zone=1;zone<=5;zone++){
  const h={zone,hp:120,dead:0,last_hit:0,x:4100,y:1440}
  const j={dash:0}
  const step=now=>advance(h,j,boss,{defense:5},now)
  step(10000)
  const cast=j.duel.cast
  names.add(cast.name)
  assert(cast.areas.some(a=>inside(a,h.x,h.y)))
  assert.equal(h.hp,120)
  assert.equal(pattern(zone,2,h,boss,false).name,'Sóng chấn động')
  j.dash=cast.at-100
  step(cast.at)
  assert.equal(h.hp,120)
  assert.equal(counter(h,j,boss,(j.duel.prompt.key+1)%4,cast.at+300,assert),0)
  assert.equal(j.duel.prompt,undefined)
  step(j.duel.next)
  step(j.duel.cast.at)
  const key=j.duel.prompt.key,end=j.duel.prompt.until
  assert.throws(()=>counter(h,j,boss,key,end+1,assert))
  assert.equal(counter(h,j,{...boss,hp:100},key,end,assert),100)
  assert.throws(()=>counter(h,j,boss,key,end,assert))
  if(zone===1)continue
  const [x,y,offset]=world.maps[zone].traps[0]
  const time=10*3800+3000-offset
  Object.assign(h,{x,y,hp:120,last_hit:0})
  step(time-1)
  assert.equal(h.hp,120)
  step(time)
  const after=h.hp
  assert(after<120)
  step(time+770)
  assert.equal(h.hp,after)
  step(time+3800)
  assert(h.hp<after)
  assert.equal(j.duel,undefined)
}
assert.equal(names.size,5)
for(const [role_name] of world.classes){
  const h={role_name,lvl:4,perks:[0,0,0],hp:50,power:0}
  const profiles=[3,13,14,15].map(item=>stats(h,[{item,slot:40}],[]))
  assert.equal(new Set(profiles.map(s=>s.delay)).size,4)
  assert.equal(new Set(profiles.map(s=>s.skillRange)).size,1)
  assert(profiles[0].range>profiles[1].range)
}
console.log('PASS five boss patterns, evasion, failed/expired/finishing inputs, timed traps and weapon profiles')
