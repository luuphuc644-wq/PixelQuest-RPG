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
// Closed discs, safe pockets, rectangles and path caps use the same units.
assert(inside([2,1,1,101,1,8],-7,1))
assert(inside([2,1,1,101,1,8],101,9))
assert(!inside([2,1,1,101,1,8],108,8))
assert(inside([2,3,4,3,4,5],0,0))
assert(!inside([0,0,0,10,5],3,3))
assert(inside([0,0,0,10,5],3,4))
assert(inside([1,2,5,6,7],8,12))
assert(!inside([1,2,5,6,7],9,12))
for(let zone=1;zone<=5;zone++){
  const h={x:4050,y:1460,zone}
  const attacks=new Set()
  for(let turn=0;turn<5;turn++){
    const wind=pattern(zone,turn,h,boss,false)
    const enraged=pattern(zone,turn,h,boss,true)
    assert.equal(enraged.name,wind.name)
    assert(wind.areas.length&&wind.kind&&wind.element)
    assert(enraged.areas.length>=wind.areas.length)
    assert(enraged.areas.every(area=>area.every(Number.isFinite)))
    attacks.add(wind.name)
  }
  assert.equal(attacks.size,5)
}
const species=new Set()
const {attack}=require('./patterns')
for(let t=0;t<world.types.length;t++){
  const skill=attack(t,{x:100,y:100},{x:193,y:120})
  if(t>=6&&t<12){assert.equal(skill,null);continue}
  assert(skill.duration>=700&&skill.reach>=70)
  assert(skill.areas.some(a=>inside(a,193,120)))
  species.add(skill.name)
}
assert.equal(species.size,11)
function slime(resist,guard,evade,leave){
  const mob={x:385,y:450,hp:20,spawn_id:0,active:true}
  const h={x:385,y:450,zone:1,hp:80,dead:0,last_hit:0}
  const j={dash:0,wake:true,guard,evade}
  const tick=ms=>advance(h,j,undefined,{defense:0,armor:{poison:resist}},ms,[mob],[{damage:20}])
  tick(5000);tick(5400)
  const cast=j.attacks[0].cast
  assert.equal(cast.kind,'slime')
  tick(cast.at-1)
  assert.equal(h.hp,80)
  if(leave)h.x+=60
  tick(cast.at)
  assert(j.attacks[0].flash)
  const final=h.hp
  tick(cast.at+1)
  assert.equal(h.hp,final)
  return 80-final
}
assert.equal(slime(0),20)
assert.equal(slime(25),15)
assert.equal(slime(0,7000),11)
assert.equal(slime(0,0,7000),0)
assert.equal(slime(0,0,0,true),0)
console.log('PASS 25 boss actions, 11 minion attacks, warnings, armor, dodge, counters and traps')
