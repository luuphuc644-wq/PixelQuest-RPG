 // The client uses the most recent server timestamp to animate warnings.
 double serverTime(){
  return state.value("now",0.0)+(GetTime()-clock)*1000.0;
 }
 int queuedCounter=-1;
 double finisher=0;
 bool counterWindow(){
  return state.contains("duel")&&state["duel"].is_object()&&state["duel"].contains("prompt")&&
   state["duel"]["prompt"]["until"].get<double>()>=serverTime();
 }
 bool counterInput(){
  if(!counterWindow()){queuedCounter=-1;return false;}
  for(int i=0;i<4;i++)if(key("ZXHN"[i]))queuedCounter=i;
  if(queuedCounter<0)return false;
  if(!busy()){
   target=num(map()["story"],"boss");
   shot=0;action("counter",target,queuedCounter);queuedCounter=-1;
   face=mobs[target].x>x?1:-1;animate(Cast,.38f);
  }
  return true;
 }
 void dangerZones(){
  if(!zone())return;
  double now=serverTime();
  for(auto& trap:map()["traps"]){
   int a=trap[0],b=trap[1];
   if(a<cameraX-60||a>cameraX+1340||b<cameraY-60||b>cameraY+780)continue;
   int phase=int(fmod(now+trap[2].get<int>(),3800.));
   bool active=phase>=3000,warn=phase>=1700;
   int c=active?0xff493b:warn?0xffb34d:0x8c81a4;
   DrawEllipse(a,b,49,47,Fade(col(0x170e29),.58f));
   DrawRing({float(a),float(b)},48,51,0,360,36,Fade(col(c),.88f));
   if(warn)DrawRing({float(a),float(b)},43,47,-90,active?270:-90+(phase-1700)*.277f,36,col(c));
   for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
    int u=a+i*22,v=b+j*19;
    tile(u-8,v-4,16,9,0x141323,3);box(u-5,v-2,10,3,c);
    if(active){
     int height=20+int(9*sin(GetTime()*19+i*j));
     if(zone()>3)DrawCircleGradient(u,v,23,Fade(col(zone()==4?0xed55ee:0xff6023),.85f),BLANK);
     for(int k=0;k<7;k++)box(u-7+k,v-k*height/7,14-k*2,height/7+2,k>=5?cream:zone()==2?0x67d9ff:zone()==3?0xbbafcf:zone()==4?0xea66bd:0xff8f33);
    }
   }
   if(warn&&hypotf(a-x,b-y)<190){
    string text=world["trapNames"][zone()];
    tile(a-70,b-78,140,26,0x241527);center(text,a,b-73,16,c);
   }
  }
  auto& duel=state["duel"];if(!duel.is_object())return;
  for(string field:{"cast","flash"}){
   if(!duel.contains(field))continue;
   auto& spell=duel[field];bool fire=field=="flash";
   double until=spell[fire?"until":"at"].get<double>();
   float f=std::clamp(float((until-now)/(fire?420:num(spell,"duration"))),0.f,1.f);
   if(f<=0&&fire)continue;
   int hue=fire?(zone()==2?0x8adfff:zone()==4?0xff66ac:0xff8a30):0xff484f;
   Color fill=Fade(col(hue),fire?.72f*f:.22f+.18f*(1-f));
   for(auto& shape:spell["areas"]){
    float a=shape[1],b=shape[2],w=shape[3],d=shape[4];
    if(shape[0]==1){
     DrawRectangle(a,b,w,d,fill);
     DrawRectangleLinesEx({a,b,w,d},3,col(hue));
     if(fire)for(int j=0;j<15;j++)flare({a+w*(j+.5f)/15,b+d*((j*7)%15+.5f)/15},hue,18*f,f);
     else for(int j=0;j<w-7;j+=18)DrawRectangle(a+j,b,6,d,Fade(col(hue),.13f));
    }else{
     DrawRing({a,b},d,w,0,360,64,fill);
     DrawRing({a,b},w-3,w,0,360,64,col(hue));
     if(d)DrawRing({a,b},d,d+3,0,360,64,col(hue));
     DrawRing({a,b},w-8,w-4,-90,270-360*f,64,col(cream));
     if(fire)for(int k=0;k<16;k++){
      float r=d+(w-d)*(1-f*.86f),p=k*PI/8;
      flare({a+r*cosf(p),b+r*sinf(p)},hue,26*f,f);
     }
    }
   }
  }
 }
 void duelHud(){
  if(!zone()||chamber()!=5)return;
  int id=map()["story"]["boss"];
  auto& boss=mobs[id];if(!boss.hp)return;
  auto& duel=state["duel"];
  string name=str(state["types"][world["spawns"][id][2].get<int>()],"name");
  panel(414,113,452,58);
  center(name+(boss.hp*2<=boss.maxhp?"   /   Cuồng nộ":"")+"    "+to_string(boss.hp)+" / "+to_string(boss.maxhp),640,121,18,0xffce8d);
  bar(432,149,416,boss.hp,boss.maxhp,0xe35059);
  if(counterWindow()){
   auto& prompt=duel["prompt"];
   int left=std::clamp(int(prompt["until"].get<double>()-serverTime()),0,1550);
   panel(435,534,410,86);
   tile(453,549,56,54,gold);
   center(string(1,"ZXHN"[num(prompt,"key")]),481,558,32,ink);
   center(boss.hp*5<=boss.maxhp?"NHẤN ĐỂ KẾT LIỄU":"NHẤN ĐỂ PHẢN CÔNG",677,549,21,gold);
   bar(528,585,302,left,1550,mint);
  }else if(duel.is_object()&&duel.contains("cast")){
   auto& cast=duel["cast"];
   panel(434,175,412,40);
   center(str(cast,"name")+"   /   Né vùng đỏ!",640,185,18,0xff9475);
  }
 }
