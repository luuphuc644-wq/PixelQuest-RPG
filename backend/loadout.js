// The equipped weapon controls reach and rhythm. Skills stay with the hero.
const kits = {
  Archer: [100,0], Warrior: [124,1], Mage: [100,2], Assassin: [108,3]
}
function maxHp(h) {
  return (kits[h.role_name]?.[0] || 100)+12*(h.lvl-1)
}
function weapon(id, role){
  const type=!id?kits[role][1]:id===3||id===6?0:id===14?2:id===15||id===50003?3:1
  const [range,delay,scale]=[[336,455,.98],[118,530,1.19],[362,560,1.12],[114,345,.83]][type]
  return {type,range,delay,scale}
}
function technique(h,j,range,now){
  if(h.role_name==='Archer'&&range>=220)return 1.12
  if(h.role_name==='Warrior'&&range<=90)return 1.10
  if(h.role_name==='Assassin'&&j.dash&&now-j.dash<1700&&j.dash!==j.ambush){
    j.ambush=j.dash
    return 1.25
  }
  return 1
}
function manaOnHit(h){return h.role_name==='Mage'?3:1}
module.exports={maxHp,weapon,technique,manaOnHit}
