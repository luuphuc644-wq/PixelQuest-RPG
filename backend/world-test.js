// Check that a character can walk from each entrance to the story objectives.
const assert = require('node:assert/strict')
const world = require('../game-client/world.json')
const { clear } = require('./combat')
const {free,room,landing,progress,record}=require('./journey')
const grid = n => Math.round(n / 16) * 16
const bosses = new Set()
for (const [zone, map] of world.maps.entries()) {
  const seen = new Set()
  const todo = [map.entry.map(grid)]
  const bounds = { blocks: map.blocks.map(([x, y, w, h]) =>
    [x - 12, y - 12, w + 24, h + 24]) }
  while (todo.length) {
    const [x, y] = todo.pop()
    const key = x + ',' + y
    if (seen.has(key) || !free(map,x,y) ||
        !clear(bounds, x, y, x, y)) continue
    seen.add(key)
    if(zone)for(const [u,v,a,b,c,d] of world.links){
      if(x===grid(a)&&y===grid(b))todo.push([grid(c),grid(d)])
      if(x===grid(c)&&y===grid(d))todo.push([grid(a),grid(b)])
    }
    todo.push([x+16,y], [x-16,y], [x,y+16], [x,y-16])
  }
  const arrivals=[map.entry]
  if(map.returnEntry)arrivals.push(map.returnEntry)
  if(zone)for(const [id,link] of world.links.entries()){
    for(const side of [0,1]){
      const [x,y]=world.landings[id].slice(2*side)
      const [sx,sy]=link.slice(2+2*side)
      assert.equal(room(x,y),link[side])
      assert(Math.hypot(x-sx,y-sy)>88)
      assert(clear(bounds,x,y,sx,sy))
      arrivals.push([x,y])
    }
  }
  for(const [x,y] of arrivals){
    assert.deepEqual(landing(map,[x,y]),[x,y],map.name+' unsafe landing '+x+','+y)
    assert(seen.has(grid(x)+','+grid(y)),map.name+' unreachable '+[x,y])
    for(const dx of [-20,0,20])for(const dy of [-20,0,20])assert(free(map,x+dx,y+dy))
  }
  if(zone){
    // Walk the unlock graph without the post-victory shortcut. A route must not
    // depend on kills in a branch the player never visits.
    for(const route of [[0,1,4,5],[0,1,3,5],[0,2,3,5]]){
      const j={wins:[],kills:[],perks:[0,0,0],branches:[]},h={zone,lvl:1}
      for(const [idx,n] of route.entries()){
        assert(progress(h,j).open[n],map.name+' locked room '+n)
        if(n===5)break
        const next=route[idx+1]
        const link=world.links.slice(0,7).find(l=>l[0]===n&&l[1]===next)
        assert(link)
        for(const [a,b] of [link.slice(2,4),link.slice(4,6)])
          assert(Math.min(a%1600,1600-a%1600,b%960,960-b%960)<=100)
        const ids=world.spawns.map((s,i)=>[s,i]).filter(([s])=>s[3]===zone&&room(...s)===n&&s[2]<6)
        assert(ids.length>=2)
        record(j,ids[0][1],zone)
        record(j,ids[0][1],zone)
        assert.equal(progress(h,j).kills[n],1)
        record(j,ids[1][1],zone)
      }
    }
    assert.equal(room(...world.spawns[map.story.boss]),5)
    if(map.next)assert.equal(room(...map.next),5)
  }
  const spawns = world.spawns.filter(s => s[3] === zone)
  const boss = world.spawns[map.story.boss ?? map.story.dummy]
  assert.deepEqual(spawns.filter(s => s[2] >= 6 && s[2] !== 7), zone ? [boss] : [])
  assert(!bosses.has(boss[2]))
  bosses.add(boss[2])
  for (const [x,y] of [...(zone?world.links.flatMap(l=>[l.slice(2,4),l.slice(4)]):[]),map.story.npc, map.gate, map.npc, map.buy, map.sell, map.next, ...spawns,...(map.traps||[])].filter(Boolean)) {
    assert(clear(bounds,x,y,x,y) && seen.has(grid(x)+','+grid(y)), map.name+' at '+x+','+y)
  }
  console.log('PASS', map.name, map.story.name, world.types[boss[2]][0], spawns.length)
}
