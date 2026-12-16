const assert = require('node:assert/strict')
const cards = require('./cards')
const { stats } = require('./combat')
const { classes } = require('../game-client/world.json')

for (let id=1;id<=100;id++) {
  const role_name=classes[id%4][0]
  const j = {wins:[1,2,3,4,5],cards:[]}
  for (let turn=0;turn<4;turn++) {
    const {draws,offer} = cards.draft({id,lvl:10,role_name},j)
    for(const c of offer)if(c>=8)assert.equal(Math.floor((c-8)/2),id%4)
    if(turn===0)assert(offer.some(c=>c>=8))
    assert.equal(draws,4-turn)
    assert.equal(new Set([...offer,...j.cards]).size,3+turn)
    j.cards.push(offer[id%3])
  }
  assert.deepEqual(cards.draft({id,lvl:10},j).offer,[])
}
assert.equal(cards.draft({id:1,lvl:1},{wins:[1]}).draws,1)
for (const [role_name] of classes) {
  const h = {role_name,lvl:1,power:0,perks:[0,0,0],hp:39,talents:8}
  const before=stats(h,[],[])
  h.cards=[cards.FOCUS,cards.FLOW,cards.HASTE,cards.GUARD]
  const after=stats(h,[],[])
  assert.equal(after.cost,5)
  assert.equal(after.crit,before.crit+6)
  assert.equal(after.speed,before.speed+16)
  assert.equal(after.defense,before.defense+6)
  h.hp=Math.ceil(require('./loadout').maxHp(h)*.4)
  assert.equal(stats(h,[],[]).defense,before.defense)
}
// Continue drafting above level five while keeping exactly four active effects.
const veteran={id:37,role_name:'Warrior',lvl:9}
const run={wins:[1,2],cards:[0,1,4,11]}
assert.equal(cards.draft(veteran,run).draws,0,'No retroactive queue on old saves')
run.usedDraws=cards.spent(veteran,run)
veteran.lvl++
const offer=cards.draft(veteran,run)
assert.equal(offer.draws,1)
assert.equal(offer.offer[0],10)
assert.throws(()=>cards.choose(veteran,run,10,-1,false,assert))
assert.throws(()=>cards.choose(veteran,run,9,0,false,assert))
assert.equal(run.usedDraws,10)
cards.choose(veteran,run,10,2,false,assert)
assert.deepEqual(run.cards,[0,1,10,11])
assert.throws(()=>cards.choose(veteran,run,10,1,false,assert))
run.wins.push(3)
cards.choose(veteran,run,null,null,true,assert)
assert.equal(cards.draft(veteran,run).draws,0)
assert.deepEqual(run.cards,[0,1,10,11])
assert.throws(()=>cards.choose(veteran,run,null,null,true,assert))
const j={dash:5000,cards:[cards.WIND,cards.FINISH]}
const mob={hp:30,maxhp:100}
assert.equal(cards.damageFactor(j,mob,true,6999),1.18)
assert.equal(cards.damageFactor(j,mob,true,7000),1)
mob.hp=29
assert.equal(cards.damageFactor(j,mob,false,5100),1.20)
assert.ok(Math.abs(cards.damageFactor(j,mob,true,5100)-1.38)<1e-6)
const h={hp:94,mp:50,lvl:1,cards:[cards.HEAL,cards.SIPHON]}
cards.recover(h,false,false)
assert.deepEqual([h.hp,h.mp],[94,50])
cards.recover(h,true,true)
assert.deepEqual([h.hp,h.mp],[99,57])
cards.recover(h,true,true)
assert.deepEqual([h.hp,h.mp],[100,60])
console.log('PASS class-specific passive cards, four roles, thresholds, 100 full drafts')
