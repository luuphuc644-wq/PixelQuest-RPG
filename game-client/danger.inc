 // The client uses the most recent server timestamp to animate warnings.
 double serverTime(){
  bool frozen=lockedDraft||menu=="Quà di tích";
  return state.value("now",0.0)+(frozen?0.0:GetTime()-clock)*1000.0;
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
  if(state["duel"].is_object())showThreat(state["duel"],true,now);
  if(state["assaults"].is_object())for(auto& intent:state["assaults"])showThreat(intent,false,now);
 }
 int dangerColor(string element){
  return element=="frost"?0x79e4ff:element=="fire"?0xff7829:element=="poison"?0xb2f24d:
    element=="shadow"?0xec75ff:0xffc065;
 }
 // Use the exact server geometry. The narrow paths include round ends and
 // the center of an annulus is deliberately left clear as a safe pocket.
 void showThreat(const J& intent,bool boss,double now){
  for(string field:{"cast","flash"}){
   if(!intent.contains(field))continue;
   const auto& spell=intent.at(field);
   bool fire=field=="flash";
   double until=spell.at(fire?"until":"at").get<double>();
   float f=std::clamp(float((until-now)/(fire?(boss?420:360):num(spell,"duration"))),0.f,1.f);
   if(f<=0&&fire)continue;
   float phase=1-f;
   string kind=spell.value("kind","fire");
   int hue=dangerColor(spell.value("element","fire"));
   int edge=fire?hue:0xff455b;
   Color rim=Fade(col(edge),fire?f:.95f);
   Color fill=Fade(col(edge),fire?.46f*f:.15f+.23f*phase);
   Color meter=Fade(col(0xffeda8),.96f);
   bool hasOrigin=spell.contains("origin");
   Vector2 origin=hasOrigin?Vector2{spell.at("origin")[0],spell.at("origin")[1]}:Vector2{};
   int idx=0;
   for(const auto& shape:spell.at("areas")){
    float a=shape[1],b=shape[2],w=shape[3],d=shape[4];
    int type=shape[0];
    bool rect=type==1,ray=type==2;
    if(type==0){
     DrawRing({a,b},d,w,0,360,64,fill);
     DrawRing({a,b},w-3,w,0,360,64,rim);
     if(d)DrawRing({a,b},d,d+3,0,360,64,rim);
     if(!fire){
      DrawRing({a,b},w-8,w-4,-90,270-360*f,64,meter);
      float dist=d+(w-d)*phase;
      DrawRing({a,b},std::max(0.f,dist-1),dist+1,0,360,48,Fade(col(edge),.68f));
      for(int j=0;j<8;j++){
       float angle=j*PI/4+phase*.6f;
       DrawPoly({a+(w-3)*cosf(angle),b+(w-3)*sinf(angle)},4,4,0,meter);
      }
      if(!d){
       DrawLine(a-9,b,a+9,b,meter);DrawLine(a,b-9,a,b+9,meter);
      }
      if(hasOrigin&&!idx&&(kind=="slime"||kind=="venom"||kind=="fang"||kind=="meteor")){
       float u=std::clamp((phase-.18f)/.82f,0.f,1.f);
       auto at=[&](float v){
        if(kind=="meteor")return Vector2{a+95*(1-v),b-355*(1-v)};
        return Vector2{origin.x+(a-origin.x)*v,origin.y-40+(b-origin.y+40)*v-80*sinf(v*PI)};
       };
       Vector2 pt=at(u);
       ribbon(at(std::max(0.f,u-.13f)),pt,10,hue);
       DrawCircleV(pt,12,col(hue));flare(pt,hue,11,1);
      }
     }else{
      float r=d+(w-d)*(.93f-.73f*f);
      DrawRing({a,b},std::max(d,r-8*f),r+1,0,360,56,Fade(WHITE,f));
      int n=std::clamp(int(w/12),7,24);
      for(int j=0;j<n;j++){
       float ang=j*2*PI/n,rr=r*(.78f+.22f*(j%2));
       if(d)rr=std::max(rr,d);
       hazardSpark({a+rr*cosf(ang),b+rr*sinf(ang)},kind,hue,f,j);
      }
      if(!d)flare({a,b},hue,36*f,f);
      if(kind=="fang")for(int k=-1;k<=1;k++)
       ribbon({a-48+k*28.f,b-70},{a+43+k*28.f,b+60},9*f,hue,f);
     }
    }else if(rect||ray){
     bool across=w>d;
     float r=ray?shape[5].get<float>():std::min(w,d)/2;
     Vector2 start=ray?Vector2{a,b}:Vector2{a+(across?0:r),b+(across?r:0)};
     Vector2 end=ray?Vector2{w,d}:Vector2{a+(across?w:r),b+(across?r:d)};
     float len=std::max(1.f,hypotf(end.x-start.x,end.y-start.y));
     float vx=(end.x-start.x)/len,vy=(end.y-start.y)/len;
     auto at=[&](float k,float s=0.f){return Vector2{start.x+k*vx-s*vy,start.y+k*vy+s*vx};};
     if(rect){
      DrawRectangle(a,b,w,d,fill);DrawRectangleLinesEx({a,b,w,d},3,rim);
     }else{
      float angle=atan2f(vy,vx)*RAD2DEG;
      DrawLineEx(start,end,r*2,fill);
      for(int k:{-1,1}){
       float q=angle-k*90;
       Vector2 pt=k>0?end:start;
       DrawCircleSector(pt,r,q,q+180,22,fill);
       DrawRing(pt,r-2,r,q,q+180,22,rim);
       DrawLineEx(at(0,k*(r-1)),at(len,k*(r-1)),2,rim);
      }
     }
     if(!fire){
      for(int k:{-1,1})DrawLineEx(at(0,k*(r-4)),at(phase*len,k*(r-4)),2,meter);
      if(ray){
       for(float k=24+fmodf(phase*90,46);k<len-5;k+=46)
        for(int sign:{-1,1})DrawLineEx(at(k-8,sign*r*.42f),at(k),3,Fade(col(0xffcc92),.62f));
       if(kind=="arrow"||kind=="ice"||kind=="claw"){
        float dist=std::max(0.f,(phase-.35f)/.65f)*len;
        Vector2 head=at(dist);
        ribbon(at(std::max(0.f,dist-51)),head,5,hue);
        for(int sign:{-1,1})ribbon(at(dist-14,sign*9),head,4,hue);
       }
      }
     }else if(kind=="chain"){
      ribbon(start,end,6,hue,f);
      for(float j=7;j<len;j+=21){
       Vector2 pt=at(j);
       DrawRing(pt,6,11,0,360,10,Fade(col(0x453254),f));
       DrawRing(pt,8,10,0,360,10,Fade(col(hue),f));
      }
     }else{
      ribbon(start,end,std::max(1.f,r*f*1.2f),hue,f);
      if(kind=="rush"||kind=="blade"||kind=="claw")
       for(int sign:{-1,1})ribbon(at(0,r*sign),at(len,-r*sign),6*f,hue,f);
      for(float j=0;j<len;j+=34)hazardSpark(at(j,.6f*r*sinf(j)),kind,hue,f,int(j));
     }
    }
    idx++;
   }
  }
 }
 void hazardSpark(Vector2 pt,const string& kind,int hue,float f,int seed){
  float size=(16+seed*13%33)*f;
  float u=pt.x,v=pt.y;
  if(kind=="ice"||kind=="hammer"||kind=="fire"||kind=="meteor"){
   bool ice=kind=="ice",stone=kind=="hammer";
   Vector2 tip{u+size*.24f,v-size*1.4f};
   DrawTriangle({u-10*f,v},{u+10*f,v},tip,Fade(col(ice?0x419cef:stone?0x95664c:0xdf4331),f));
   ribbon({u-9*f,v},tip,6*f,hue,f);
   if(!stone)flare(tip,hue,size*.32f,f);
  }else if(kind=="venom"||kind=="slime"){
   DrawCircle(u,v-size,5+size*.17f,Fade(col(hue),f));
   DrawCircle(u-1,v-size-2,2,Fade(WHITE,f));
  }else if(kind=="seal"||kind=="moon"){
   DrawPolyLinesEx({u,v-size*.45f},4,5+10*f,seed*27,2,Fade(col(hue),f));
   DrawRectangle(u-2,v-size,4,5,Fade(WHITE,f));
  }else flare(pt,hue,13*f,f);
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
