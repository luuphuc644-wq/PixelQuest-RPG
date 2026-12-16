const assert=require('node:assert/strict')
const {list,targets,modifier,shape,apply}=require('./abilities')
const {roles,profile,weaponId,enrich,rollDrop,gear}=require('./loot')
const {stats}=require('./combat')
const {draft}=require('./cards')
const p={x:0,y:0},a={x:90,y:0,hp:50,spawn_id:0}
const mobs=[a,{x:130,y:14,hp:80,spawn_id:1},{x:123,y:42,hp:0},{x:99,y:2,active:false,hp:50},{x:1000,y:0,hp:40}]
for (const [i,role_name] of roles.entries()){
  const h={id:42,zone:1,role_name,lvl:12,power:0,perks:[0,0,0],hp:40,cards:[],...p}
  const j={wins:[],cards:[]}
  for(let tier=1;tier<=6;tier++){
    const id=weaponId(role_name,tier)
    assert.equal(profile(id).type,i)
    const styles=new Set()
    const zone=tier===6?5:tier
    for(let n=0;n<1000;n++){
      const item=gear.get(rollDrop(zone,tier===6,n/1000,role_name))
      if(item?.kind!=='weapon')continue
      assert.equal(item.tier,tier)
      assert.equal(profile(item.id).role,role_name)
      assert(!item.special)
      styles.add(profile(item.id).effect)
    }
    assert.equal(styles.size,3)
    assert.equal(enrich({id,kind:'weapon'},roles[(i+1)%4]).compatible,false)
    assert.equal(enrich({id,kind:'weapon'},role_name).compatible,true)
  }
  const st=stats(h,[],[])
  const spells=list(h,st)
  assert.equal(spells.length,3)
  assert.equal(spells[0].level,1)
  assert(spells[1].level>1&&spells[2].level>spells[1].level)
  for(const s of spells){
    assert(s.windup<s.cooldown&&s.cost>=1&&s.range>0)
    assert.equal(targets(h,a,mobs,s,()=>true).length,2)
    assert.equal(targets(h,a,mobs,s,()=>false).length,1)
  }
  const hits=mobs.slice(0,2)
  apply(h,j,1,hits,5000)
  if(i===1)assert.equal(j.guard,8000)
  if(i===2)assert.equal(j.slow[0],8000)
  if(i===3)assert.equal(j.evade,5600)
  apply(h,j,2,hits,6000)
  if(i===1)assert.equal(h.hp,56)
  h.cards=[8+2*i,9+2*i]
  const enhanced=stats(h,[],[])
  if(!i)assert(enhanced.range>st.range&&enhanced.delay<st.delay)
  if(i===1)assert.equal(enhanced.defense-st.defense,4)
  if(i===2)assert(list(h,enhanced)[0].radius>spells[0].radius&&enhanced.cost<st.cost)
  if(i===3)assert(enhanced.crit>st.crit&&enhanced.dashDelay<st.dashDelay)
  for(let lvl=1;lvl<=6;lvl++)assert.equal(draft({...h,lvl},j).draws,Math.min(4,lvl-1))
}
for(const effect of ['chain','pierce','cleave']){
  const area=shape({effect,range:220})
  assert.equal(targets(p,a,mobs,area,()=>true).length,2)
}
assert.equal(modifier('fire','frost',a),1.25)
assert.equal(modifier('venom','beast',a),1.25)
assert.equal(modifier('heavy','heavy',a),1.18)
console.log('PASS 12 abilities, wall occlusion, area hits, role cards, item profiles and special effects')
