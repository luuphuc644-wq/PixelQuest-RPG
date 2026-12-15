const cards = require('./cards')
const world = require('../game-client/world.json')
const room = (x,y) => x >= 3200 ? 4 + Number(y >= 960) : Number(x >= 1600) + 2 * Number(y >= 960)
function free(map,x,y) {
  const [left,top,right,bottom] = map.bounds
  return x >= left && x <= right && y >= top && y <= bottom &&
    !map.blocks.some(([a,b,w,h]) => x > a-12 && x < a+w+12 && y > b-12 && y < b+h+12)
}
// Keep arrival points in their destination room with room to take a step.
function landing(map,point) {
  const [x,y] = point
  const target = room(x,y)
  for (let radius=0;radius<=192;radius+=8) {
    for (let a=x-radius;a<=x+radius;a+=8)
      for (let b=y-radius;b<=y+radius;b+=8) {
        if(Math.max(Math.abs(a-x),Math.abs(b-y))!==radius || room(a,b)!==target)continue
        if([[-20,-20],[20,-20],[-20,20],[20,20],[0,0]].every(([dx,dy])=>free(map,a+dx,b+dy)))
          return [a,b]
      }
  }
  throw new Error('No clear landing in '+map.name)
}
function progress(h,j) {
  const kills = [0,0,0,0,0,0]
  for (const id of j.kills) {
    const [x,y,,zone] = world.spawns[id]
    if (zone === h.zone) kills[room(x,y)]++
  }
  const won = j.wins.includes(h.zone)
  const earned = Math.min(6, Math.floor(h.lvl/2) + j.wins.length +
    Number(j.branches.length > 0))
  return { ...cards.draft(h,j), kills, won, cores:earned-j.perks.reduce((a,b)=>a+b,0),
    perks:j.perks, open:[true,won||kills[0]>=2,won||kills[0]>=2,
      won||kills[1]>=2||kills[2]>=2, won||kills[1]>=2, won||kills[3]>=2||kills[4]>=2] }
}
function record(j,id,z) {
  if (!j.kills.includes(id)) j.kills.push(id)
  if (world.maps[z].story.boss === id && !j.wins.includes(z)) j.wins.push(z)
  const {kills} = progress({zone:z,lvl:1},j)
  if (kills[1]>=2 && kills[2]>=2 && !j.branches.includes(z)) j.branches.push(z)
}
function scale(zone,x,y,boss) {
  if(!zone)return 1
  return boss ? 1.9 + zone*.14 : [1.1,1.23,1.25,1.38,1.4,1.45][room(x,y)]
}
module.exports={landing,free,room,progress,record,scale}
