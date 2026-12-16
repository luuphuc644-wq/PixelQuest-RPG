const world=require('../game-client/world.json')
const {roles}=require('./loot')

function list(h,stats){
  return world.abilities[roles.indexOf(h.role_name)].map(spell=>({
    ...spell,
    cost: Math.max(1,spell.cost-12+stats.cost),
    cooldown:h.shrines?.[5]===2?Math.round(.85*spell.cooldown):spell.cooldown,
    radius: spell.shape==='blast' && h.cards.includes(13) ? Math.round(spell.radius*1.2) : spell.radius,
  }))
}
function shape(stats) {
  switch(stats.effect){
    case 'pierce': return {shape:'line',range:stats.range,radius:38,limit:3}
    case 'chain': return {shape:'chain',range:stats.range,radius:185,limit:3}
    case 'cleave': return {shape:'fan',range:stats.range,radius:.15,limit:3}
    default: return null
  }
}
const distance=(a,b)=>Math.hypot(a.x-b.x,a.y-b.y)
// The server decides which additional enemies are in the area and have line of sight.
function targets(h,primary,mobs,area,visible){
  const hit=[primary]
  if(!area)return hit
  const length=distance(h,primary)
  const vx=length?(primary.x-h.x)/length:1,vy=length?(primary.y-h.y)/length:0
  const others=mobs.filter(m=>m!==primary&&m.hp>0&&m.active!==false)
  if(area.shape==='chain'){
    while(hit.length<area.limit){
      const last=hit.at(-1)
      const next=others.filter(m=>!hit.includes(m)&&distance(last,m)<=area.radius&&visible(last,m))
        .sort((a,b)=>distance(last,a)-distance(last,b))[0]
      if(!next)break
      hit.push(next)
    }
    return hit
  }
  for(const m of others.sort((a,b)=>distance(primary,a)-distance(primary,b))){
    if(hit.length>=area.limit)break
    const d=distance(h,m)
    const along=(m.x-h.x)*vx+(m.y-h.y)*vy
    const across=Math.abs((m.y-h.y)*vx-(m.x-h.x)*vy)
    const inside=area.shape==='blast'?distance(primary,m)<=area.radius:
      area.shape==='nova'?d<=area.radius:
      area.shape==='fan'?d<=area.range&&along>=area.radius*d:
      along>=0&&along<=area.range&&across<=area.radius
    if(inside&&visible(h,m)&&(area.shape!=='blast'||visible(primary,m)))hit.push(m)
  }
  return hit
}
function modifier(effect,family,mob){
  if(effect==='heavy'&&family==='heavy')return 1.18
  if(effect==='fire'&&family==='frost'||effect==='frost'&&family==='fire'||
     effect==='venom'&&family==='beast'||effect==='reap'&&mob.hp*2<mob.maxhp)return 1.25
  return 1
}
function apply(h,j,index,hits,now){
  if(index===1){
    if(h.role_name==='Warrior')j.guard=now+3000
    if(h.role_name==='Assassin')j.evade=now+600
    if(h.role_name==='Mage'){
      j.slow ||= {}
      for (const m of hits) if(m.spawn_id!==world.maps[h.zone].story.boss)j.slow[m.spawn_id]=now+3000
    }
  }
  if(index===2&&h.role_name==='Warrior')h.hp=Math.min(require('./loadout').maxHp(h),h.hp+hits.length*8)
}
module.exports={list,shape,targets,modifier,apply}
