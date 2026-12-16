 // Ground markers precede contact. Impact data comes from the server so that
 // a miss never displays damage, and secondary targets get their own effects.
 float hitFromX=0,hitFromY=0,hitDuration=.34f;
 int impactSpell=0,hitHue=0;
 string hitStyle;
 struct Contact {Vector2 pt;int damage,type;bool defeated;};
 std::vector<Contact> contacts;
 int attackHue(){
  string style=state["stats"].value("effect","");
  if(style=="fire")return 0xff7830;
  if(style=="venom")return 0xa5f95c;
  if(style=="frost")return 0x76eaff;
  if(style=="chain")return 0xc597ff;
  if(style=="reap")return 0xff486e;
  if(style=="pierce")return 0x6af8ff;
  const int color[]={0x7ff994,0xffc155,0x9a9aff,0xb577ff};
  return color[role];
 }
 void confirmImpact(bool power,bool counter){
  contacts.clear();
  for(auto& v:state["impacts"]){
   int id=num(v,"id");
   contacts.push_back({{v["x"],v["y"]},num(v,"damage"),world["spawns"][id][2],!mobs[id].hp});
  }
  if(contacts.empty())return;
  hitFromX=x;hitFromY=y;
  impactX=contacts[0].pt.x;impactY=contacts[0].pt.y-21;
  hitDuration=counter?.53f:power?.63f:.34f;
  impactUntil=GetTime()+hitDuration;
  impactSpell=counter?-1:spellId;burst=power;dealt=num(state,"damage");
  hitHue=counter?gold:power?spellHue(spellId):attackHue();
  hitStyle=state["stats"].value("effect","");
  media.play(counter?4:power?15:14);
 }
 Vector2 orbit(Vector2 c,float angle,float radius){
  return {c.x+cosf(angle)*radius,c.y+sinf(angle)*radius};
 }
 Vector2 mixPt(Vector2 from,Vector2 to,float k){
  return {from.x+(to.x-from.x)*k,from.y+(to.y-from.y)*k};
 }
 void flare(Vector2 at,int hue,float size,float alpha=1){
  if(size<.35f||alpha<.01f)return;
  DrawCircleGradient(at.x,at.y,size*2,Fade(col(hue),.45f*alpha),BLANK);
  for(int k=0;k<4;k++){
   float theta=k*PI/2;
   Vector2 a={cosf(theta),sinf(theta)};
   DrawTriangle({at.x-a.y*size*.23f,at.y+a.x*size*.23f},
                {at.x+a.x*size,at.y+a.y*size},
                {at.x+a.y*size*.23f,at.y-a.x*size*.23f},Fade(WHITE,alpha));
  }
 }
 void ribbon(Vector2 a,Vector2 b,float width,int hue,float alpha=1){
  if(hypotf(a.x-b.x,a.y-b.y)<.1f||alpha<.01f)return;
  DrawLineEx(a,b,width*2,Fade(col(hue),.23f*alpha));
  DrawLineEx(a,b,width,Fade(col(hue),alpha));
  DrawLineEx(a,b,std::max(1.f,width*.31f),Fade(WHITE,alpha));
 }
 void crescent(Vector2 c,float angle,float length,float r,float width,int hue,float alpha){
  constexpr int steps=21;
  for(int i=0;i<steps;i++){
   float u=i/float(steps),a=angle-length*u,b=angle-length*(u+1.f/steps);
   float w=std::max(1.f,width*sqrtf(1-u)*(.63f+.37f*sinf(u*PI*1.7f)));
   float v=alpha*(1-u*.86f);
   DrawLineEx(orbit(c,a,r),orbit(c,b,r),w*2.1f,Fade(col(hue),.27f*v));
   DrawLineEx(orbit(c,a,r),orbit(c,b,r),w,Fade(col(hue),v));
   DrawLineEx(orbit(c,a,r+w*.37f),orbit(c,b,r+w*.37f),w*.34f,Fade(WHITE,v));
  }
  flare(orbit(c,angle,r),hue,width,alpha);
 }
 void arrow(Vector2 head,float dir,float len,float width,int hue,float alpha=1.f){
  Vector2 tail=orbit(head,dir,-len);
  ribbon(tail,head,width,hue,alpha);
  for(int sign:{-1,1}){
   ribbon(orbit(head,dir+sign*.51f,-width*3.6f),head,width*.83f,hue,alpha);
   Vector2 barb=orbit(tail,dir,len*.15f);
   ribbon(orbit(barb,dir+sign*.48f,-width*2.7f),barb,width*.53f,hue,alpha*.78f);
  }
  flare(head,hue,width*1.46f,alpha);
 }
 void energyArc(Vector2 start,Vector2 end,float beat,int hue,float width,float alpha){
  Vector2 last=start;
  float dir=atan2f(end.y-start.y,end.x-start.x)+PI/2;
  for(int j=1;j<=12;j++){
   float k=j/12.f;
   Vector2 p=orbit(mixPt(start,end,k),dir,(j%2?1:-1)*(9+6*cosf(beat*30+j*23))*sinf(k*PI));
   ribbon(last,p,width,hue,alpha);
   if(j%4==0)flare(p,hue,7,alpha);
   last=p;
  }
 }
 void magicCircle(Vector2 c,float r,float phase,float alpha,int hue,int i){
  // Runes trace the exact blast radius. The outer marks and the inner star
  // rotate against one another throughout summoning and release.
  int points=i==1?6:i==2?8:5;
  int edge=i==0?0xffc375:i==1?0xc5fcff:0xffdb92;
  DrawCircleGradient(c.x,c.y,r*1.2f,Fade(col(hue),.31f*alpha),BLANK);
  DrawRing(c,r*.87f,r*.99f,0,360,72,Fade(col(0x281a62),.53f*alpha));
  for(float k:{.36f,.83f,.87f,.98f})
   DrawRing(c,r*k-1,r*k+1.6f,0,360,72,Fade(col(k>.85f?edge:hue),alpha));
  for(int j=0;j<points;j++){
   float a=j*2*PI/points-phase*.64f;
   float q=a+(i==2?3.f:2.f)*2*PI/points;
   DrawLineEx(orbit(c,a,r*.82f),orbit(c,q,r*.82f),3,Fade(col(hue),.91f*alpha));
   DrawLineEx(orbit(c,a,r*.77f),orbit(c,q,r*.77f),1.35f,Fade(WHITE,.87f*alpha));
   Vector2 tip=orbit(c,a,r*.83f);
   DrawPoly(tip,4,8,45,Fade(col(hue),alpha));flare(tip,edge,7,alpha);
  }
  for(int j=0;j<32;j++){
   float a=phase*.31f+2*PI*j/32;
   Vector2 tile=orbit(c,a,r*.925f);
   if(j%4==0){
    DrawPoly(tile,4,7,a*RAD2DEG,Fade(col(edge),alpha));
    DrawPoly(tile,4,4,a*RAD2DEG,Fade(WHITE,alpha));
   }else{
    DrawLineEx(orbit(c,a,r*.899f),orbit(c,a,r*.95f),2,Fade(WHITE,alpha));
    DrawLineEx(orbit(c,a,r*.95f),orbit(c,a+.029f,r*.929f),2,Fade(col(hue),alpha));
   }
  }
  for(int j=0;j<4;j++){
   float a=phase+j*PI/2;
   DrawRing(c,r*1.022f,r*1.04f,a*RAD2DEG,a*RAD2DEG+50,18,Fade(col(hue),alpha));
  }
 }
 void iceSpike(Vector2 p,float h,int hue,float alpha){
  float w=h*.22f;
  Vector2 tip{p.x+w*.72f,p.y-h};
  DrawTriangle({p.x-w,p.y},{p.x+w,p.y},tip,Fade(col(0x3979d1),alpha));
  DrawTriangle({p.x-w,p.y},{p.x,p.y+4},tip,Fade(col(hue),alpha));
  ribbon({p.x-w,p.y},tip,3,hue,alpha);
  ribbon({p.x,p.y},tip,2,0xc4faff,alpha);
  flare(tip,hue,w*.67f,alpha);
 }
 void meteor(Vector2 center,float t,float scale,int hue){
  float k=std::max(.0f,1.f-t*t);
  Vector2 head{center.x+124*k,center.y-400*k};
  float dir=-1.27f;
  for(int i=0;i<7;i++){
   float angle=dir+(i-3)*.066f;
   Vector2 to=orbit(head,angle,(196-abs(3-i)*26)*scale);
   ribbon(head,to,(i==3?24:9)*scale,i%2?hue:0xff9860,1-abs(i-3)*.16f);
   flare(to,hue,6*scale);
  }
  DrawCircleV(head,29*scale,col(hue));
  DrawCircleV(head,24*scale,col(0xff8937));
  DrawCircleV(head,18*scale,col(0xffde66));
  DrawCircleV(head,12*scale,WHITE);flare(head,0xffb649,33*scale);
  for(int i=0;i<10;i++){
   Vector2 p=orbit(head,dir+sinf(i*45.f)*.47f,(32+110*fmodf(t*3+i*.618f,1.f))*scale);
   DrawPoly(p,4,(3+i%4)*scale,0,col(i%2?cream:hue));
  }
 }
 void groundCast(){
  if(shot<=0||!magic||target<0||target>=int(mobs.size()))return;
  auto& s=state["spells"][spellId];
  float t=std::clamp(1-shot/windup,0.f,1.f),r=s["radius"],range=s["range"];
  string shape=str(s,"shape");
  Vector2 here{x,y},aim{mobs[target].drawX,mobs[target].drawY};
  float dir=atan2f(aim.y-y,aim.x-x);
  int hue=spellHue(spellId);
  float a=std::min(1.f,t*5);
  if(role==2){magicCircle(aim,r,2.5f*t,a,hue,spellId);return;}
  if(shape=="blast"||shape=="nova"){
   Vector2 c=shape=="blast"?aim:here;
   DrawRing(c,r-3,r,0,360,68,Fade(col(hue),.83f*a));
   DrawRing(c,r*t*.96f,r*t*.96f+4,0,360,68,Fade(col(hue),.52f*a));
   for(int j=0;j<12;j++){
    float ang=j*PI/6+t*.4f;
    Vector2 point=orbit(c,ang,r-4);
    DrawPoly(point,4,j%3?4:8,ang*RAD2DEG,Fade(col(hue),a));
    DrawLineEx(orbit(c,ang,r-8),orbit(c,ang,r-19),2,Fade(WHITE,a));
   }
  }else if(shape=="line"){
   DrawLineEx(here,orbit(here,dir,range),r*2,Fade(col(hue),.1f*a));
   for(int sign:{-1,1}){
    Vector2 p=orbit(here,dir+sign*PI/2,r);
    DrawLineEx(p,orbit(p,dir,range),2,Fade(col(hue),.72f*a));
   }
  }else if(shape=="fan"){
   float half=acosf(r);
   DrawRing(here,range-3,range,(dir-half)*RAD2DEG,(dir+half)*RAD2DEG,40,Fade(col(hue),a));
   for(int sign:{-1,1})DrawLineEx(here,orbit(here,dir+sign*half,range),2,Fade(col(hue),.6f*a));
  }
 }
 void castEffect(){
  if(target<0||target>=int(mobs.size()))return;
  auto& m=mobs[target];
  float t=std::clamp(1-shot/windup,0.f,1.f);
  float u=std::clamp((t-.22f)/.78f,0.f,1.f);
  Vector2 start{x,y-28},aim{m.drawX,m.drawY-23},foot{m.drawX,m.drawY};
  float len=std::max(1.f,hypotf(aim.x-x,aim.y-start.y));
  float dir=atan2f(aim.y-start.y,aim.x-start.x);
  int hue=magic?spellHue(spellId):attackHue();
  auto pt=[&](float dist,float offset=0.f){return orbit(orbit(start,dir,dist),dir+PI/2,offset);};
  auto& s=state["spells"][spellId];
  float radius=magic?s["radius"].get<float>():0.f;
  string style=state["stats"].value("effect","");
  if(magic){
   DrawCircleGradient(x,y-35,75,Fade(col(hue),.36f*t),BLANK);
   for(int j=0;j<9;j++){
    float k=fmodf(j/9.f+t,1.f);
    DrawPoly({x+(38-23*k)*cosf(j*2.4f+2*t),y-6-78*k},4,2+3*k,0,Fade(col(j%3?hue:cream),sinf(k*PI)));
   }
  }
  if(role==2){
   Vector2 tip{x+face*28.f,y-43-16*sinf(t*PI)};
   flare(tip,hue,13+9*t);
   if(!magic){
    Vector2 head=mixPt(tip,aim,u);
    if(style=="chain")energyArc(tip,head,t,hue,5,1);
    else{
     ribbon(mixPt(tip,aim,std::max(0.f,u-.34f)),head,9,hue);
     for(int i:{1,-1}){
      Vector2 last=head;
      for(int j=1;j<=8;j++){
       float k=std::max(0.f,u-.035f*j);
       Vector2 p=orbit(mixPt(tip,aim,k),dir+PI/2,13*i*sinf(j*.49f)*sinf(7*k));
       ribbon(p,last,3,hue,1-j*.087f);last=p;
      }
     }
     DrawPoly(head,6,13,t*230,col(hue));DrawPoly(head,4,9,t*180,WHITE);flare(head,hue,14);
    }
   }else if(spellId==0){
    if(t>.28f)meteor(aim,std::max(0.f,(t-.28f)/.72f),1,hue);
   }else if(spellId==1){
    for(int j=0;j<9;j++){
     Vector2 p=orbit(foot,j*PI*2/9,radius*.77f);
     float size=std::clamp((t-.25f-j*.045f)*2.3f,0.f,1.f);
     if(size>0)iceSpike(p,size*(52+17*(j%3)),hue,size);
    }
   }else if(t>.2f){
    for(int j=0;j<7;j++){
     Vector2 p=j?orbit(foot,j*2.4f,radius*(.44f+.08f*(j%4))):aim;
     float f=std::max(.0f,(t-.2f)/.8f);
     meteor(p,powf(f,1.0f+j*.15f),j?.43f:.96f,hue);
    }
   }
   return;
  }
  if(role==0){
   if(magic&&spellId==1){
    for(int k=0;k<16;k++){
     float v=std::clamp((t-.1f-(k%4)*.07f)*1.46f,0.f,1.f);
     if(v<=0)continue;
     Vector2 p=orbit(foot,k*2.4f,k==0?0:radius*(.28f+.125f*(k%6)));
     p.y-=335*(1-v*v);p.x+=96*(1-v*v);
     arrow(p,1.85f,62,4.5f,hue,v<1?1.f:.5f);
    }
   }else if(magic&&spellId==2){
    float limit=acosf(radius);
    for(int k=-4;k<=4;k++){
     float angle=dir+limit*k/4;
     Vector2 head=orbit(start,angle,26+s["range"].get<float>()*u*.94f);
     arrow(head,angle,75,k?5:9,hue);
    }
   }else{
    float d=20+std::max(0.f,len-20)*u;
    if(magic||style=="pierce")d=20+(std::max(30.f,len)-20)*u*1.19f;
    if(t<.22f){flare(pt(26),hue,9+40*t);return;}
    Vector2 head=pt(d);
    arrow(head,dir,std::min(d,magic?122.f:66.f),magic?9:4,hue);
    if(magic)for(int k:{-1,1})for(int j=0;j<14;j++){
     auto path=[&](float h){return pt(d*h,k*(11+13*u)*sinf(3*PI*h)*sinf(PI*h));};
     ribbon(path(j/14.f),path((j+1)/14.f),4,hue,.91f);
    }
   }
   return;
  }
  bool heavy=style=="heavy";
  float r=std::max(44.f,std::min(len,magic?123.f:heavy?123.f:88.f));
  if(role==1){
   if(magic&&spellId==1){
    for(int i:{-1,1})crescent(start,2*PI*u+(i>0?0:PI),2.65f,43+u*(radius-43),21,hue,1);
   }else if(magic&&spellId==2){
    float d=u*s["range"].get<float>();
    ribbon(pt(18),pt(d),16,hue);
    for(int sign:{-1,1}){
     ribbon(pt(d*.45f,radius*sign),pt(d),7,hue);
     crescent(pt(d*.6f),dir+sign*.75f,sign*1.19f,radius*.75f,10,hue,.82f);
    }
   }else{
    float end=dir-1.95f+(magic?2.6f:3.19f)*u;
    crescent(start,end,2.36f,r,magic?22:heavy?18:13,hue,.96f);
    crescent(start,end-.29f,1.83f,r*.74f,6,hue,.71f);
    if(magic)ribbon({aim.x+36*(1-u),aim.y-186*(1-u)},aim,14,hue,u);
   }
   return;
  }
  if(magic&&spellId==1){
   float d=u*s["range"].get<float>();
   for(int j=1;j<=3;j++){
    Vector2 p=pt(d*(1-j*.19f),sinf(j*3.6f)*20);
    media.draw(3,Attack,t*.22f,p.x,p.y+29,face,1,Fade(col(hue),.69f-j*.14f),false);
   }
   for(int k:{-1,1})ribbon(pt(0,k*32),pt(d,-k*24),7,hue);
  }else if(magic&&spellId==2){
   for(int j=0;j<4;j++)crescent(start,dir+2*PI*t+j*PI/2,1.36f,58+(radius-58)*u,17,hue,1);
  }else for(int k:{-1,1}){
   crescent(start,dir+k*(-1.5f+2.77f*u),k*1.44f,r*(k>0?1:.84f),magic?17:9,k>0?hue:0x6bf7ed,1);
   if(magic)ribbon(pt(0,k*39),pt(len*u,k*(39-u*82)),6,hue);
  }
 }
 void strikeEffect(){
  float f=std::clamp(float((impactUntil-GetTime())/hitDuration),0.f,1.f);
  float u=1-f,px=impactX,py=impactY;
  Vector2 start{hitFromX,hitFromY-25},aim{px,py},foot{px,py+21};
  float dir=atan2f(py-start.y,px-start.x);
  int hue=hitHue;
  float r=(burst?77:36)*(1-f*f)+6;
  DrawCircleGradient(px,py,r+28,Fade(col(hue),f*.64f),BLANK);
  if(burst&&impactSpell>=0){
   auto& s=state["spells"][impactSpell];
   float range=s["range"],radius=s["radius"];
   string shape=str(s,"shape");
   float v=std::min(1.f,u*2);
   if(shape=="line"){
    Vector2 end=orbit(start,dir,range);
    ribbon(start,end,17*f,hue,f*.86f);
    for(int k:{-1,1}){
     float d=f*radius*k*.68f;
     ribbon(orbit(start,dir+PI/2,d),orbit(end,dir+PI/2,d),4*f,hue,f);
    }
   }
   if(role==0){
    if(impactSpell==0)arrow(orbit(start,dir,range),dir,119,9*f,hue,f);
    else if(impactSpell==1){
     for(int j=0;j<16;j++){
      Vector2 p=orbit(foot,j*2.4f,j==0?0:radius*(.28f+.125f*(j%6)));
      arrow(p,1.85f,35,4,hue,f);
      flare(p,hue,18*f,f);
     }
     DrawRing(foot,radius*(1-f*.6f),radius*(1-f*.6f)+5*f,0,360,60,Fade(col(hue),f));
    }else{
     float limit=acosf(radius);
     for(int j=-4;j<=4;j++){
      float a=dir+limit*j/4;
      ribbon(orbit(start,a,range*u),orbit(start,a,range),5*f,hue,f);
     }
    }
   }else if(role==1){
    if(impactSpell==0){
     for(int i=0;i<10;i++){
      float a=i*PI/5;
      Vector2 end=orbit(foot,a,radius*(1-f*f*.78f)),mid=orbit(foot,a+.16f,radius*.52f*v);
      float h=f*(32+14*(i%3));
      DrawLineEx(foot,mid,9*f,Fade(col(0x341b23),f));
      ribbon(foot,mid,4,hue,f);ribbon(mid,end,5,hue,f);
      DrawTriangle({end.x-11*f,end.y},{end.x+10*f,end.y},{end.x+9*cosf(a),end.y-h},Fade(col(0xba4932),f));
      ribbon({end.x-8*f,end.y},{end.x+9*cosf(a),end.y-h},5,hue,f);
     }
    }else if(impactSpell==1){
     for(int k:{-1,1})crescent(start,u*2*PI+(k>0?0:PI),2.86f,radius*f,18*f,hue,f);
    }else{
     for(int j=0;j<7;j++){
      Vector2 p=orbit(start,dir,range*(j+1)*.14f);
      ribbon({p.x,p.y-188*f},p,13*f,hue,f);flare(p,hue,19*f,f);
     }
    }
   }else if(role==2){
    magicCircle(foot,radius,2.5f+u*1.64f,f,hue,impactSpell);
    float wave=radius*(1-f*f*.82f);
    DrawRing(foot,std::max(0.f,wave-12*f),wave,0,360,68,Fade(col(hue),.89f*f));
    if(impactSpell==1){
     for(int j=0;j<9;j++){
      Vector2 p=orbit(foot,j*PI*2/9,radius*.77f);
      iceSpike(p,(52+17*(j%3))*std::min(1.f,f*1.5f),hue,f);
     }
    }else{
     for(int j=0;j<(impactSpell==2?7:1);j++){
      Vector2 p=j?orbit(foot,j*2.4f,radius*(.44f+.08f*(j%4))):aim;
      ribbon({p.x+89*f,p.y-287*f},p,(j?13:29)*f,hue,f);
      flare(p,j?hue:0xffb64a,(j?32:65)*f,f);
     }
     for(int j=0;j<15;j++){
      Vector2 p=orbit(foot,j*2.4f,wave);
      ribbon(p,{p.x+9*f,p.y-65*f},5*f,j%2?hue:0xffb248,f);
     }
    }
   }else if(impactSpell==2){
    for(int j=0;j<5;j++)crescent(start,5*u+j*PI*.4f,1.69f,radius*(1-u*.52f),16*f,hue,f);
   }else{
    for(int k:{-1,1}){
     float d=radius*(.65f+u);
     ribbon({px-d,py-k*d*.8f},{px+d,py+k*d*.8f},14*f,hue,f);
     ribbon({px-d-5,py-k*d*.8f+9},{px+d-5,py+k*d*.8f+9},3,0x76eeff,f);
    }
   }
  }else if(!burst){
   if(hitStyle=="pierce")ribbon(start,orbit(start,dir,state["stats"].value("range",385)),7*f,hue,f);
   if(hitStyle=="fire")for(int j=0;j<6;j++){
    float xx=px+(j-3)*9;
    ribbon({xx,py+9},{xx+7,py-(28+13*(j%3))*f},6,hue,f);
   }
   if(hitStyle=="frost")for(int j=-1;j<=1;j++)iceSpike({px+j*14.f,py+14},f*(55-abs(j)*14),hue,f);
   if(role==1||role==3)for(int k:{-1,1})ribbon({px-28,py-k*32},{px+28,py+k*32},6*f,hue,f);
  }
  Vector2 prev=start;
  int j=0;
  for(auto& hit:contacts){
   Vector2 p{hit.pt.x,hit.pt.y-25};
   if(!burst&&hitStyle=="chain")energyArc(prev,p,u,hue,5*f,f);
   prev=p;
   flare(p,hue,(burst?35:21)*f*f,f);
   int fragments=hit.defeated?20:burst?12:7;
   for(int i=0;i<fragments;i++){
    float a=i*2.39996f,k=r*(.47f+i%6*.13f);
    int tint=i%3==0?cream:hit.defeated?monsterHue(hit.type):hue;
    DrawRectangle(p.x+k*cosf(a),p.y+k*sinf(a)+23*u*u-(hit.defeated?42*u:0),3+i%5,2+i%5,Fade(col(tint),f));
   }
   if(zone()&&hit.damage>0){
    int top=p.y-(bossType(hit.type)?185:132)+42*f-(j%2)*18;
    center("-"+to_string(hit.damage),p.x+1,top+2,24,0x19132d);
    center("-"+to_string(hit.damage),p.x,top,24,burst?gold:cream);
   }
   j++;
  }
 }
 void motionEffect(){
  if(state["journey"].is_object()){
   float guard=state["journey"].value("guardLeft",0)*.001f-(GetTime()-clock);
   float evade=state["journey"].value("evadeLeft",0)*.001f-(GetTime()-clock);
   if(guard>0||evade>0){
    int tone=guard>0?0x79d6ff:0xc27dff;
    float a=float(fmod(GetTime()*155,360.));
    for(int i=0;i<3;i++){
     DrawRing({x,y-34},45,48,a+i*120,a+i*120+85,18,Fade(col(tone),.76f));
     flare(orbit({x,y-34},(a+i*120)*DEG2RAD,46),tone,7);
    }
   }
  }
  if(motion==Hurt&&hold>GetTime()){
   float f=(hold-GetTime())/.23f;
   for(int k=0;k<8;k++){
    float u=k*PI/4,d=42-20*f;
    ribbon({x+d*cosf(u),y-20+d*sinf(u)},{x+(d+9)*cosf(u),y-20+(d+9)*sinf(u)},3,0xff5569,f);
   }
  }
  if(dash>0)for(int j=-2;j<=2;j++){
   float extent=55+20*cosf(j*3.f);
   Vector2 start={x-dy*j*9,y-26+dx*j*9};
   ribbon(start,{start.x-dx*extent,start.y-dy*extent},5,0x7dcffd,.79f);
  }
  if(anim>0&&dash<=0)for(int k=0;k<5;k++){
   float f=fmodf(anim*.3f+k*.2f,1.f);
   DrawRectangle(x-dx*30*f+sinf(k*4.f)*6,y-dy*30*f-9*f,5,4,Fade(col(cream),(1-f)*.45f));
  }
 }
