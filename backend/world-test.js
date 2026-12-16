// Check that a character can walk from each entrance to the story objectives.
const assert = require('node:assert/strict')
const world = require('../game-client/world.json')
const { clear } = require('./combat')
const {free,room,landing,progress,record,plans,stage,scheduleRespawn,respawnDue,resetRoom}=require('./journey')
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
    // Clear, respawn and clear again in every room. A defeat in the first
    // wave can't start a timer or force a player to restart it mid-fight.
    for(let n=0;n<6;n++){
      const [x,y]=world.spawns[plans[zone][n][0][0]]
      const j={wins:[],kills:[],perks:[0,0,0],branches:[],shrines:{},respawns:{99:123}}
      const h={zone,lvl:1,x,y,hp:100}
      const start=1760000000000
      for(let cycle=0;cycle<2;cycle++){
        const first=stage(h,j)
        assert(!first.done&&!first.respawnAt)
        assert.deepEqual(first.active,plans[zone][n][0])
        while(!stage(h,j).done){
          const a=stage(h,j)
          scheduleRespawn(h,j,a,start)
          assert(!respawnDue(h,a,start+60000))
          assert.deepEqual(j.respawns,{99:123})
          for(const id of a.active)record(j,id,zone)
        }
        const cleared=stage(h,j)
        if(cleared.special&&!cycle){
          assert(cleared.prize)
          scheduleRespawn(h,j,cleared,start)
          assert(!respawnDue(h,cleared,start+60000))
          assert.deepEqual(j.respawns,{99:123})
          j.shrines[zone]=2
        }
        // A cleared room from an older save, without a deadline, reopens.
        assert(respawnDue(h,stage(h,j),start))
        scheduleRespawn(h,j,stage(h,j),start)
        const waiting=stage(h,j)
        const deadline=start+(n===5?30000:15000)
        assert.equal(waiting.respawnAt,deadline)
        assert(!respawnDue(h,waiting,deadline-1))
        assert(!respawnDue({...h,dead:1},waiting,deadline))
        assert(!respawnDue({...h,hp:0},waiting,deadline))
        assert(respawnDue(h,waiting,deadline))
        const routes=progress(h,j).open
        assert.deepEqual(resetRoom(h,j,waiting),plans[zone][n].flat())
        assert.deepEqual(progress(h,j).open,routes)
        assert(progress(h,j).complete[n])
        assert.deepEqual(j.respawns,{99:123})
        assert.equal(j.cleared.length,1)
        assert.equal(j.wins.length,Number(n===5))
      }
    }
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
        const ids=world.spawns.map((s,i)=>[s,i]).filter(([s])=>s[3]===zone&&room(...s)===n)
        assert(ids.length>=2)
        record(j,ids[0][1],zone)
        record(j,ids[0][1],zone)
        assert.equal(progress(h,j).kills[n],1)
        assert(!progress(h,j).open[next])
        for(const [,id] of ids.slice(1))record(j,id,zone)
        assert(progress(h,j).complete[n])
        assert.equal(require('./journey').stage(h,j,n).prize,n===3||n===4)
      }
    }
    assert.equal(room(...world.spawns[map.story.boss]),5)
    if(map.next)assert.equal(room(...map.next),5)
  }
  const spawns = world.spawns.filter(s => s[3] === zone)
  const boss = world.spawns[map.story.boss ?? map.story.dummy]
  assert.deepEqual(spawns.filter(s => s[2] >= 6 && s[2] <=11 && s[2] !== 7), zone ? [boss] : [])
  assert(!bosses.has(boss[2]))
  bosses.add(boss[2])
  for (const [x,y] of [...(zone?world.links.flatMap(l=>[l.slice(2,4),l.slice(4)]):[]),map.story.npc, map.gate, map.npc, map.buy, map.sell, map.next, ...spawns,...(map.traps||[])].filter(Boolean)) {
    assert(clear(bounds,x,y,x,y) && seen.has(grid(x)+','+grid(y)), map.name+' at '+x+','+y)
  }
  console.log('PASS', map.name, map.story.name, world.types[boss[2]][0], spawns.length)
}
