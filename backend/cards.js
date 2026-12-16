const { maxHp } = require('./loadout')
const { cards } = require('../game-client/world.json')
// Persistent IDs correspond to the shared card catalog. Append new entries only.
const FOCUS=0, FLOW=1, WIND=2, HEAL=3, FINISH=4, GUARD=5, SIPHON=6, HASTE=7

// A four-slot deck limits power, not the number of future choices. Old saves
// should only be prompted for picks left open by the previous four-card rule.
function spent(h,j){
  return j.usedDraws ?? ((j.cards?.length||0)+Math.max(0,h.lvl-1+j.wins.length-4))
}
function draft(h, j) {
  const deck = j.cards || []
  const used=spent(h,j)
  const draws=Math.max(0,h.lvl-1+j.wins.length-used)
  const offer = []
  if (draws) {
    // Same hand on reload. Sampling without replacement excludes earlier choices.
    const role=require('./loot').roles.indexOf(h.role_name)
    const pool = cards.map((_,i)=>i).filter(i=>!deck.includes(i) &&
      (cards[i].role===undefined || cards[i].role===role))
    let seed = (h.id ^ (used+1)*0x9e3779b9) >>> 0
    for (let i=0;i<3;i++) {
      seed = (Math.imul(1664525,seed)+1013904223) >>> 0
      const signature=pool.filter(id=>cards[id].role===role)
      const candidates=i===0&&signature.length?signature:pool
      const chosen=candidates[(seed>>>8)%candidates.length]
      pool.splice(pool.indexOf(chosen),1)
      offer.push(chosen)
    }
  }
  return { deck, offer, draws }
}

function choose(h,j,id,slot,keep,check){
  const current=draft(h,j)
  check(current.draws>0,'Đã hết lượt chọn thẻ')
  const used=spent(h,j)
  if(keep){
    check(j.cards.length===4,'Hãy lấp đầy bộ thẻ trước')
  }else{
    check(current.offer.includes(id),'Thẻ không thuộc lượt chọn này')
    if(j.cards.length<4)j.cards.push(id)
    else {
      check(Number.isInteger(slot)&&slot>=0&&slot<4,'Chọn một ô thẻ cần thay')
      j.cards[slot]=id
    }
  }
  j.usedDraws=used+1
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
module.exports = { spent,choose,recover,FOCUS,FLOW,WIND,HEAL,FINISH,GUARD,SIPHON,HASTE,draft,damageFactor }
