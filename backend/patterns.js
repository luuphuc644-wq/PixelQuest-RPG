const disk=(x,y,r,inner=0)=>[0,x,y,r,inner]
const box=(x,y,w,h)=>[1,x,y,w,h]
const ray=(x,y,angle,length,width)=>[2,x,y,Math.round(x+length*Math.cos(angle)),Math.round(y+length*Math.sin(angle)),width]
const spokes=(x,y,dir,count,len,width)=>Array.from({length:count},(_,k)=>ray(x,y,dir+k*2*Math.PI/count,len,width))
const orbit=(x,y,dir,count,dist,r)=>Array.from({length:count},(_,k)=>{
  const a=dir+k*2*Math.PI/count
  return disk(Math.round(x+Math.cos(a)*dist),Math.round(y+Math.sin(a)*dist),r)
})
function pattern(zone,turn,h,boss,angry){
  const x=Math.round(h.x),y=Math.round(h.y),a=Math.round(boss.x),b=Math.round(boss.y)
  const dir=Math.atan2(y-b,x-a)
  const row=box(x-300,y-43,600,86),col=box(x-43,y-300,86,600)
  const k=turn%5
  if(k===2)return {name:'Sóng chấn động',areas:[disk(a,b,angry?335:285,93)],kind:'ring',element:'physical'}
  const move=k<2?k:k-1
  const choices=[
    null,
    [
      ['Nanh trăng',[disk(x,y,103)],'fang'],
      ['Vồ xuyên bóng',[ray(a,b,dir,590,50)],'rush'],
      ['Ba vết cào',[-1,0,1].map(s=>ray(a,b,dir+s*.56,455,25)),'claw'],
      ['Trăng khuyết',[disk(x,y,160,63),...orbit(x,y,dir,3,230,43)],'moon']
    ],[
      ['Mưa tinh thể',[disk(x,y,76),disk(x+128,y-75,66),disk(x-128,y+75,66)],'ice'],
      ['Lăng kính',spokes(a,b,dir,6,485,28),'beam'],
      ['Địa tầng',[box(x-360,y-37,720,74),box(x-360,y+128,720,54),box(x-360,y-182,720,54)],'ice'],
      ['Băng vỡ',[disk(x,y,67),...orbit(x,y,dir,6,174,54)],'ice']
    ],[
      ['Xiềng ngục',[row,col],'chain'],
      ['Lưỡi hái kép',[disk(a,b,235,90),ray(a,b,dir,520,32)],'blade'],
      ['Lồng sắt',[box(x-116,y-122,232,30),box(x-116,y+92,232,30),box(x-120,y-109,30,218),box(x+90,y-109,30,218),disk(x,y,44)],'chain'],
      ['Kéo xích',spokes(a,b,dir,5,540,28),'chain']
    ],[
      ['Ấn bóng tối',[disk(x,y,69),disk(x,y,260,164)],'seal'],
      ['Gươm nhật thực',spokes(x,y,Math.PI/4,4,360,36),'blade'],
      ['Sân chầu cháy',[disk(x,y,85),...orbit(x,y,dir,5,225,77)],'fire'],
      ['Tàn ảnh',[ray(a,b,dir,550,43),disk(x-150,y,83),disk(x+150,y,83)],'rush']
    ],[
      ['Hơi thở rồng',[turn%2?row:col,disk(x,y,96)],'fire'],
      ['Cánh hỏa ngục',[-2,-1,0,1,2].map(s=>ray(a,b,dir+s*.4,580,25)),'fire'],
      ['Mưa dung nham',[disk(x,y,82),...orbit(x,y,dir,5,215,83)],'meteor'],
      ['Long mạch',[disk(a,b,135),...spokes(a,b,dir,6,540,29)],'beam']
    ],
  ]
  const [name,areas,kind]=choices[zone][move]
  if(angry)areas.push(disk(a,b,76))
  return {name,areas,kind,element:['','physical','frost','physical','shadow','fire'][zone]}
}
function inside([type,a,b,w,d,r],x,y){
  if(type===1)return x>=a&&x<=a+w&&y>=b&&y<=b+d
  if(type===2){
    const dx=w-a,dy=d-b
    const f=Math.max(0,Math.min(1,((x-a)*dx+(y-b)*dy)/(dx*dx+dy*dy||1)))
    return Math.hypot(x-a-f*dx,y-b-f*dy)<=r
  }
  const dist=Math.hypot(x-a,y-b)
  return dist<=w&&dist>=d
}
// Enemy intent is fixed at wind-up. Once the signal appears the player can dodge.
function attack(t,m,h){
  const x=Math.round(h.x),y=Math.round(h.y),a=Math.round(m.x),b=Math.round(m.y)
  const dir=Math.atan2(y-b,x-a)
  const entries={
    0:['Dịch nhầy','poison','slime',75,710,[disk(x,y,48)]],
    1:['Tên gai','physical','arrow',345,900,[ray(a,b,dir,365,23)]],
    2:['Sói vồ','physical','rush',187,780,[ray(a,b,dir,201,33)]],
    3:['Lao xương','physical','arrow',350,930,[ray(a,b,dir,378,25)]],
    4:['Búa nện','physical','hammer',104,1040,[disk(a,b,117)]],
    5:['Kiếm đen','shadow','blade',158,860,[ray(a,b,dir,195,41)]],
    12:['Bào tử','poison','venom',340,1160,[disk(x,y,77)]],
    13:['Mũi băng','frost','ice',350,1150,[-.36,0,.36].map(d=>ray(a,b,dir+d,385,15))],
    14:['Vòng hồn','shadow','seal',345,1170,[disk(x,y,115,59),disk(x,y,29)]],
    15:['Đốm lửa','fire','meteor',360,1230,[disk(x-55,y,63),disk(x+55,y,63)]],
    16:['Khiên đồng','physical','hammer',146,1210,[disk(a,b,159,56)]],
  }
  if(!entries[t])return null
  const [name,element,kind,reach,duration,areas]=entries[t]
  return {name,element,kind,reach,duration,areas}
}
module.exports={inside,pattern,attack}
