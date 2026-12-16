// IDs 50001–50012 belong to existing saves. New families use their own range.
const roles = ['Archer','Warrior','Mage','Assassin']
const gear = new Map()
const forgeStep = 2, maxRank = 6
const sets = ['Briar','Moon','Crystal','Dusk','Ember','Dragon']
const setsVi = ['gai','ánh trăng','pha lê','hoàng hôn','tàn lửa','rồng']
const defenses = [
  ['Kháng độc 24%', {poison:24}],
  ['Tốc độ +12', {speed:12}],
  ['Kháng băng 30%  ·  Tốc độ -4', {frost:30,speed:-4}],
  ['Kháng bóng tối 28%', {shadow:28}],
  ['Kháng lửa 32%  ·  Tốc độ -6', {fire:32,speed:-6}],
  ['Kháng lửa 30%  ·  Kháng độc 20%', {fire:30,poison:20}],
]
// family, interval, reach, damage multiplier, passive, description
const styles = [
  [[0,390,350,.84,'rapid','Bắn nhanh  ·  lực mỗi tên giảm'],
   [0,555,420,1.04,'pierce','Xuyên tối đa 3 mục tiêu'],
   [0,510,410,1.04,'frost','Băng  ·  +25% lên hệ lửa']],
  [[1,475,136,1.06,'cleave','Chém lan tối đa 3 mục tiêu'],
   [1,710,154,1.58,'heavy','Đòn chậm  ·  +18% lên giáp nặng'],
   [1,540,145,1.16,'fire','Lửa  ·  +25% lên hệ băng']],
  [[2,495,388,.99,'fire','Lửa  ·  +25% lên hệ băng'],
   [2,635,405,1.07,'chain','Chớp nối tối đa 3 mục tiêu'],
   [2,535,395,1.04,'frost','Băng  ·  +25% lên hệ lửa']],
  [[3,295,125,.72,'rapid','Liên kích nhanh  ·  lực mỗi nhát giảm'],
   [3,410,132,.92,'venom','Độc  ·  +25% lên hệ thú'],
   [3,455,140,1.03,'reap','+25% khi mục tiêu dưới nửa máu']],
]
const series = [
  ['Cung gió','Cung xuyên tinh','Cung băng'],
  ['Kiếm lốc','Trọng kiếm','Kiếm lửa'],
  ['Trượng hỏa','Trượng sét','Trượng băng'],
  ['Song đao','Nanh độc','Dao đoạt hồn'],
]
const legacy = {3:[0,0],6:[0,1],13:[1,0],14:[2,0],15:[3,0],50003:[3,1]}
function weaponId(role,tier,special=false,variant=0) {
  return 60000+roles.indexOf(role)*100+(special?50:variant*10)+tier
}
for (const [index,name] of sets.entries()) {
  const tier = index+1
  for (const kind of ['weapon','armor']) {
    const weapon = kind==='weapon'
    const id = 50001+index*2+(weapon?0:1)
    gear.set(id,{id,tier,kind,name:name+(weapon?' Blade':' Mail'),
      price:35+tier*25,bonus:weapon?6+5*tier:2+2*tier})
    if (weapon && id!==50003) legacy[id]=[1,index%3]
  }
  for(const [r,role] of roles.entries()) {
    // Keep the original base and shrine IDs. Two other rolls let a player
    // change attack style without having to abandon the tier of the weapon.
    for(const style of [0,1,2,3]) {
      const special=style===3
      if (special && tier===1) continue
      const id=weaponId(role,tier,special,style)
      const variant=(index+(special?1:style))%3
      const label=series[r][variant]+' '+setsVi[index]+(special?' EX':'')
      gear.set(id,{id,tier,kind:'weapon',name:label,price:35+tier*25,
        bonus:6+tier*5+(special?2:0),special})
      legacy[id]=[r,variant]
    }
  }
}
function profile(id) {
  const [r,v]=legacy[id] || [1,0]
  const [type,delay,range,scale,effect,trait]=styles[r][v]
  return {role:roles[r],type,delay,range,scale,effect,trait}
}
function enrich(item,role) {
  const g=gear.get(item.id)
  item.tier=g?.tier ?? (['material','mana','potion'].includes(item.kind)?0:1)
  if(item.kind==='weapon') {
    item.profile=profile(item.id)
    item.compatible=item.profile.role===role
    item.trait=item.profile.trait
    item.special=!!g?.special
  } else if (item.kind==='armor') {
    const [trait,mods]=defenses[item.tier-1]
    Object.assign(item,{trait,mods})
  }
  return item
}
function rollDrop(zone,boss,roll=Math.random(),role='Warrior') {
  const tier=Math.min(6,Math.max(1,zone+(boss?1:0)))
  const chance=boss?.65:.36
  if(roll<chance){
    // Within the weapon roll, favor a repeatable base item for the forge.
    const pick=roll/chance
    return weaponId(role,tier,false,pick<.55?0:pick<.8?1:2)
  }
  if(boss||roll<.59)return 50000+tier*2
  if(roll<.69)return 1
  if(roll<.74)return 2
  return 5
}
// Rank belongs to the stack, never to a global catalog row.
function forge(bag,source,remove,add,check) {
  const rank=source.rank||0
  check(rank<maxRank,'Vũ khí đã đạt bậc tối đa')
  const rows=bag.filter(s=>(s.slot<40||s.slot>=48)&&s.item===source.item&&(s.rank||0)===rank)
  check(rows.reduce((n,s)=>n+s.qty,0)>=3,'Cần 3 vũ khí cùng loại và cùng bậc')
  let need=3
  // Consume smaller stacks first to free a slot when the bag is full.
  for(const stack of rows.sort((a,b)=>a.qty-b.qty||a.slot-b.slot)){
    const used=Math.min(need,stack.qty)
    remove(stack,used)
    need-=used
    if(!need)break
  }
  const fits = bag.filter(s=>s.slot<40).length<40 ||
    bag.some(s=>s.slot<40 && s.item===source.item && s.rank===rank+1 && s.qty<99)
  add(source.item,1,fits?0:48,rank+1)
  return rank+1
}
module.exports={gear,roles,rollDrop,weaponId,profile,enrich,forge,forgeStep,maxRank}
