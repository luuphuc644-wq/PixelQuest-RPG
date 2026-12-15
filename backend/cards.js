const { maxHp } = require('./loadout')
const { cards } = require('../game-client/world.json')
// Persistent IDs correspond to the shared card catalog. Append new entries only.
const FOCUS=0, FLOW=1, WIND=2, HEAL=3, FINISH=4, GUARD=5, SIPHON=6, HASTE=7

function draft(h, j) {
  const deck = j.cards || []
  const draws = Math.max(0, Math.min(4, Number(h.lvl >= 2) + j.wins.length) - deck.length)
  const offer = []
  if (draws) {
    // Same hand on reload. Sampling without replacement excludes earlier choices.
    const pool = cards.map((_,i)=>i).filter(i=>!deck.includes(i))
    let seed = (h.id ^ (deck.length+1)*0x9e3779b9) >>> 0
    for (let i=0;i<3;i++) {
      seed = (Math.imul(1664525,seed)+1013904223) >>> 0
      offer.push(pool.splice((seed>>>8)%pool.length,1)[0])
    }
  }
  return { deck, offer, draws }
}

function damageFactor(j, mob, skill, now) {
  let bonus = 0
  if (skill && j.cards.includes(WIND) && j.dash && now-j.dash<2000) bonus+=.18
  if (j.cards.includes(FINISH) && mob.hp < mob.maxhp*.3) bonus+=.20
  return 1+bonus
}
function recover(h, skill, killed) {
  if (skill && h.cards.includes(HEAL)) h.hp = Math.min(maxHp(h),h.hp+5)
  if (killed) h.mp = Math.min(60, h.mp + (h.cards.includes(SIPHON) ? 7 : 4))
}
module.exports = { recover,FOCUS,FLOW,WIND,HEAL,FINISH,GUARD,SIPHON,HASTE,draft,damageFactor }
