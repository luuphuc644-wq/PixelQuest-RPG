// Build a walkable grid per chamber once. When an obstacle breaks sight,
// all enemies in the wave can share a single reverse flood from the hero.
const cache=new WeakMap()
const step=32, cols=50,rows=30
function navigation(map,h,clear) {
  const left=Math.floor(h.x/1600)*1600, top=Math.floor(h.y/960)*960
  const px=i=>left+(i%cols+.5)*step,py=i=>top+(Math.floor(i/cols)+.5)*step
  const key=top*5000+left
  if(!cache.has(map))cache.set(map,new Map())
  const rooms=cache.get(map)
  if(!rooms.has(key)){
    const bounds={blocks:map.blocks.map(([x,y,w,d])=>[x-10,y-10,w+20,d+20])}
    const [l,t,r,b]=map.bounds
    rooms.set(key,Array.from({length:rows*cols},(_,i)=>{
      const x=px(i),y=py(i)
      return x>=l&&x<=r&&y>=t&&y<=b&&clear(bounds,x,y,x,y)
    }))
  }
  const free=rooms.get(key)
  function closest(pt){
    let best=-1,dist=Infinity
    for(let i=0;i<free.length;i++)if(free[i]){
      const d=(pt.x-px(i))**2+(pt.y-py(i))**2
      if(d<dist&&clear(map,pt.x,pt.y,px(i),py(i))){best=i;dist=d}
    }
    return best
  }
  const start=closest(h)
  const next=new Int16Array(free.length).fill(-1)
  const queue=[]
  if(start>=0){queue.push(start);next[start]=start}
  for(let n=0;n<queue.length;n++){
    const i=queue[n]
    for(const k of [i-1,i+1,i-cols,i+cols]){
      if(!free[k]||next[k]!==-1||Math.abs(i%cols-k%cols)>1)continue
      next[k]=i
      queue.push(k)
    }
  }
  return mob=>{
    let idx=closest(mob)
    if(idx<0||next[idx]===-1)return h
    for(let n=0;n<8&&next[idx]!==idx;n++){
      const dest=next[idx]
      if(!clear(map,mob.x,mob.y,px(dest),py(dest)))break
      idx=dest
    }
    return {x:px(idx),y:py(idx)}
  }
}
module.exports={navigation}
