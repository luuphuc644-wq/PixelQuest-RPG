#include "media.hpp"
#include <filesystem>
#include <vector>
#include <iostream>
struct Mob {
 float x,y;
 int hp,maxhp=1;
 double revive;
 float drawX=0,drawY=0;
 void smooth(float dt){
  const float f=1-expf(-dt*14);
  drawX+=(x-drawX)*f;
  drawY+=(y-drawY)*f;
 }
};
struct Game {
 Media media;
 int role=0,page=0;
 double practiceUntil=0;int practiceDamage=0;
 double tick=0,motionStart=0,hold=0;
 Motion motion=Idle;
 bool queuedRescue=false,running=false,queuedInteract=false;
 void animate(Motion m,float duration=0){
  if(m!=motion||duration){motion=m;motionStart=GetTime();hold=motionStart+duration;}
 }
 J world,state,heroes=J::array();
#ifdef __EMSCRIPTEN__
 bool waiting=false;
#else
 Api api;
 std::future<Reply> pending;
#endif
 string screen="login",menu,task,message,heroPath,fields[4],selectedName;
 int vaultSlot=48;
 int field=0,slot=0,moveFrom=-1,target=-1,face=1;
 bool offline=false,quit=false,closing=false,magic=false;
 float x=400,y=352,stamina=100,dash=0,cool=0,hurt=0,shot=0,dx=1,dy=0,anim=0;
 double skillReady=0,dashReady=0,queuedDash=0,impactUntil=0,arrived=0;
 float impactX=0,impactY=0;
 int dealt=0;
 bool burst=false;
 double notice=0,saved=0,clock=0;
 std::vector<Mob> mobs;
 bool busy(){
#ifdef __EMSCRIPTEN__
 return waiting;
#else
 return pending.valid();
#endif
 }
 void note(string s){message=s;notice=GetTime()+3;}
 void go(string page){screen=page;screenAt=GetTime();reveal=false;field=0;for(auto& f:fields)f.clear();menu="";moveFrom=-1;}
 void request(string tag,string path,J b=nullptr,string method=""){
  if(busy())return;
  task=tag;
#ifdef __EMSCRIPTEN__
  waiting=true;
  if(method.empty())method=b.is_null()?"GET":"POST";
  browserSend(path.c_str(),b.dump().c_str(),method.c_str());
#else
  pending=std::async(std::launch::async,[this,path,b,method]{
   try{return api.request(path,b,method.empty()?(b.is_null()?"GET":"POST"):method);}
   catch(...){return Reply{0,nullptr};}
  });
#endif
 }
 void action(string op,int id=0,int pos=-1,int to=0){
  if(busy()||offline)return;
  request(op,heroPath+"/action",{{"op",op=="leave"||op=="exit"?"save":op},{"id",id},{"slot",pos},{"to",to},{"x",int(round(x))},{"y",int(round(y))},{"version",state["h"]["version"]}});
 }
 J bodyArmor=J::object();
 void sync(bool reset){
  auto body=findRow("bag","slot",41);
  bodyArmor=body.empty()?J::object():findRow("items","id",num(body,"item"));
  int tint=bodyArmor.empty()?0:tierColor(bodyArmor.value("tier",0));
  auto hand=findRow("bag","slot",40);
  int held=hand.value("item",-1);
  if(tint!=media.armor||held!=media.held){
   media.held=held;
   media.glow=held>=50001?tierColor((held-49999)/2):held==13?gold:0;
   EndTextureMode();media.bake(tint);BeginTextureMode(canvas);
  }
  auto& h=state["h"];
  clock=GetTime();tick=clock;
  auto& journey=state["journey"];
  skillReady=clock+num(journey,"castLeft")*.001;
  dashReady=clock+num(journey,"dashLeft")*.001;
  for(int i=0;i<4;i++)if(world["classes"][i][0]==h["role_name"])role=i;
  if(reset){
   notice=0;queuedCounter=-1;finisher=0;queuedRescue=queuedInteract=false;queuedDash=impactUntil=0;hold=0;arrived=GetTime();
   x=num(h,"x");y=num(h,"y");mobs.clear();shot=dash=hurt=cool=0;stamina=100;
   for(auto& p:world["spawns"])mobs.push_back({p[0],p[1],0,0});
   menu="";moveFrom=-1;
  }
  for(auto& v:state["mobs"]){
   auto& m=mobs.at(num(v,"spawn_id"));
   bool resetPose=!m.hp||reset;
   m.hp=num(v,"hp");m.maxhp=num(v,"maxhp");m.x=v["x"];m.y=v["y"];
   if(resetPose){m.drawX=m.x;m.drawY=m.y;}
   m.revive=clock+(v["revive"].get<double>()-state["now"].get<double>())/1000;
  }
  saved=clock;
  if(num(h,"dead"))menu="Fallen";
 }
 void poll(){
#ifdef __EMSCRIPTEN__
  if(!waiting)return;
  char* raw=browserAnswer();
  if(!raw)return;
  auto result=J::parse(raw,nullptr,false);free(raw);waiting=false;
  Reply res{0,nullptr};
  if(result.is_object())res={result.value("status",0),result["body"]};
#else
  if(!busy()||pending.wait_for(std::chrono::seconds(0))!=std::future_status::ready)return;
  auto res=pending.get();
#endif
  if(res.status!=200){
   closing=false;
   if(res.status==401){go("login");offline=false;}
   if(!res.status||res.status>=500){
    offline=screen=="game";note("Mất kết nối, chưa xác nhận lưu");return;
   }
   if(res.status==409&&screen=="game"){note("Dữ liệu đã thay đổi, đang tải lại");request("load",heroPath);return;}
   note(vi(res.body["error"].is_object()?res.body["error"].value("message","Request failed"):"Try again later"));return;
  }
  offline=false;
  auto& data=res.body["data"];
  if(task=="register"){go("login");note("Đã tạo tài khoản, hãy đăng nhập");}
  else if(task=="login")request("list","characters");
  else if(task=="list"){heroes=data;go("heroes");}
  else if(task=="logout")go("login");
  else{
   if(!data.contains("journey")||!data["journey"].contains("draws")||!data["stats"].contains("maxHp")){note("Khởi động lại máy chủ để cập nhật thế giới");go("login");return;}
   bool victory=task!="load"&&num(data["h"],"victory")&& !num(state["h"],"victory");
   int previousArmor=bodyArmor.value("id",0);
   int oldCores=task=="load"?0:cores();
   int oldDraws=task=="load"?0:draws();
   int previousHand=media.held;
   state=data;screen="game";sync(task=="load"||task=="portal"||task=="respawn"||task=="passage"||task=="rescue");
   if(task=="dash"){
    dash=num(world["timing"],"immune")*.001f;
    stamina=std::max(0.f,stamina-25);media.play(1);animate(Dodge,dash);
   }
   if((task=="hit"||task=="skill")&&target>=0&&target<int(mobs.size())){
    impactX=mobs[target].drawX;impactY=mobs[target].drawY-21;impactUntil=GetTime()+(task=="skill"?.53:.29);
    burst=task=="skill";dealt=num(state,"damage");
   }
   if(task=="counter"){
    dealt=num(state,"damage");
    if(dealt>0){
     burst=true;impactX=mobs[target].drawX;impactY=mobs[target].drawY-28;
     finisher=impactUntil=GetTime()+.53;media.play(4);
    }else note("Sai phím. Đợi cơ hội tiếp theo!");
   }
   if(!data.value("event","").empty()){
    hurt=.8f;media.play(3);animate(Hurt,.21f);note(str(data,"event"));
   }
   if(victory){menu="Victory";media.play(4);}
   if((task=="use"||task=="unequip")&&previousArmor!=bodyArmor.value("id",0)){
    note((bodyArmor.empty()?string("Đã tháo giáp"):vi(str(bodyArmor,"name")))+"   Thủ "+to_string(num(state["stats"],"defense")));
    media.play(4);
   }else if(previousHand!=media.held&&task!="load"){media.play(4);note("Đã đổi vũ khí");}
   else if(task=="use"){animate(Drink,.4f);media.play(5);}
   if(task=="claim"||task=="learn"||task=="pickup"||task=="buy")media.play(4);
   if(task=="hurt"){media.play(3);animate(Hurt,.23f);}
   if(task=="leave")request("list","characters");
   if(task=="exit")quit=true;
   if(!zone()&&num(state,"damage")){practiceDamage=num(state,"damage");practiceUntil=GetTime()+.85;}
   else if(num(state,"damage"))note(to_string(num(state,"damage"))+" sát thương"+(num(state,"loot")?"   +"+to_string(num(state,"loot"))+" vàng   +KN":""));
   if(task=="pickup")note("+1 "+vi(state.value("lootName","vật phẩm")));
   if(num(state,"loot"))note(state.value("lootName","").empty()?"Đã đầy, hãy nhặt bớt vật phẩm":"Rơi ra: "+vi(str(state,"lootName"))+"   +"+to_string(num(state,"loot"))+" vàng");
   if(task=="deposit"||task=="withdraw"){moveFrom=-1;media.play(4);note(task=="deposit"?"Đã gửi vào kho (B)":"Đã chuyển về túi (I)");}
   if(task=="storyStart"){menu="";note(zone()?"Đã nhận nhiệm vụ. Nhấn M để tìm trùm":"Đến sân tập bên phải Mira");}
   if(task=="storyClaim"){media.play(4);note("Đã nhận thưởng chương!");}
   if(task=="claim")note("Đã nhận thưởng!");
   if(task=="buy"||task=="sell")note("Số dư: "+to_string(num(state["h"],"gold"))+" vàng");
   if(task=="heal")note("Đã hồi đầy máu và năng lượng");
   if(task=="save")note("Đã lưu tiến trình");
   if(task=="core"){media.play(4);note("Đã gắn lõi");}
   if(task!="load"&&cores()>oldCores)note("Nhận lõi nâng cấp! Nhấn L để chọn.");
   if(task=="card"){media.play(4);note("Đã gắn thẻ kỹ năng");}
   if(task!="load"&&draws()>oldDraws){media.play(4);note("Có thẻ mới! Nhấn V để chọn 1 trong 3 thẻ.");}
   if(task=="rescue")note("Đã về đầu vùng");
  }
 }
 #include "lobby.inc"
 int zone(){return num(state["h"],"zone");}
 J& map(){return world["maps"][zone()];}
 float distance(J& p){return hypotf(x-p[0].get<float>(),y-p[1].get<float>());}
 bool freeAt(float a,float b){
  auto& limits=map()["bounds"];
  if(a<limits[0].get<float>()||a>limits[2].get<float>()||b<limits[1].get<float>()||b>limits[3].get<float>())return false;
  for(auto& p:map()["blocks"]){
   float l=p[0],t=p[1];
   if(a>l-12&&a<l+p[2].get<int>()+12&&b>t-12&&b<t+p[3].get<int>()+12)return false;
  }
  return true;
 }
 J& type(int i){return world["types"][world["spawns"][i][2].get<int>()];}
 #include "danger.inc"
 void update(float dt){
  if(offline||closing||num(state["h"],"dead"))return;
  if(!busy()&&GetTime()-saved>30&&shot<=0){action("save");return;}
  if(menu=="Story"&&key(KEY_E)&&!busy()){
   auto& story=state["story"];int stage=num(story,"stage");
   if(num(story,"chapter")==zone()&&stage!=1)action(stage==0?"storyStart":"storyClaim",zone());
   else menu="";
   return;
  }
  if(key(KEY_R)&&(menu.empty()||menu=="Pause"))queuedRescue=true;
  if(queuedRescue&&!busy()){queuedRescue=false;action("rescue");return;}
  if(key(KEY_ESCAPE)){moveFrom=-1;menu=menu.empty()?"Pause":"";return;}
  for(auto [k,s]:std::vector<std::pair<int,string>>{{KEY_V,"Thẻ kỹ năng"},{KEY_L,"Lõi nâng cấp"},{KEY_I,"Bag"},{KEY_B,"Vault"},{KEY_C,"Hero"},{KEY_T,"Talents"},{KEY_M,"Map"},{KEY_Q,"Quests"}})
   if(key(k)){page=0;menu=menu==s?"":s;}
  if(menu.size()){if(menu!="Bag")moveFrom=-1;queuedCounter=-1;return;}

  if(counterInput())return;
  if(key(KEY_SPACE))queuedDash=GetTime()+.32;
  if(queuedDash>GetTime()&&!busy()&&dashReady<=GetTime()&&stamina>=25&&shot<=0){
   float a=IsKeyDown(KEY_D)-IsKeyDown(KEY_A),b=IsKeyDown(KEY_S)-IsKeyDown(KEY_W);
   float len=hypotf(a,b);
   if(len){dx=a/len;dy=b/len;if(a)face=a>0?1:-1;}
   queuedDash=0;action("dash");return;
  }
  if(key(KEY_F)){
   float best=96;int id=-1;
   for(auto& d:state["drops"]){
    float r=hypotf(x-num(d,"x"),y-num(d,"y"));
    if(r<best){best=r;id=num(d,"id");}
   }
   if(id<0)note("Hãy đến gần vật phẩm");else action("pickup",id);
  }
  if(key(KEY_E)||queuedInteract){
   if(busy()){queuedInteract=true;return;}
   queuedInteract=false;
   if(zone())for(int i=0;i<int(world["links"].size());i++){
    if(i==7&&!won())continue;
    auto& l=world["links"][i];int here=chamber();
    if(l[0]!=here&&l[1]!=here)continue;
    int k=l[0]==here?2:4;
    if(hypotf(x-l[k].get<float>(),y-l[k+1].get<float>())<86){action("passage",i);return;}
   }
   if(distance(map()["gate"])<84||(map().contains("next")&&distance(map()["next"])<84)){action("portal");return;}
   if(!zone())for(string trade:{"buy","sell"}){
    if(distance(map()[trade])>108)continue;
    moveFrom=-1;page=0;slot=0;animate(Talk,.8f);media.play(0);
    menu=trade=="buy"?"Shop":"Sell";return;
   }
   if(!zone()&&distance(map()["npc"])<108){moveFrom=-1;page=0;animate(Talk,.8f);media.play(0);menu="Keeper";return;}
   if(distance(map()["story"]["npc"])<106){animate(Talk,.8f);media.play(0);menu="Story";return;}
   note("Đến gần người hướng dẫn hoặc cổng. Nhấn M để xem bản đồ");
  }
  if(busy()&&(task=="passage"||task=="rescue"||task=="portal"||task=="leave"||task=="exit"))return;
  float a=IsKeyDown(KEY_D)-IsKeyDown(KEY_A),b=IsKeyDown(KEY_S)-IsKeyDown(KEY_W),len=hypotf(a,b);
  if(dash>0)len=0;
  if(len){dx=a/len;dy=b/len;if(a)face=a>0?1:-1;}
  bool run=len&&IsKeyDown(KEY_LEFT_SHIFT)&&stamina>1;
  running=run;float speed=dash>0?635:num(state["stats"],"speed")*(run?1.55f:1.f);
  stamina=std::clamp(stamina+(run?-23:15)*dt,0.f,100.f);
  if(len||dash>0){
   anim+=dt*speed/18;
   int steps=1+int(speed*dt/4);
   for(int j=0;j<steps;j++){
    float nx=x+dx*speed*dt/steps,ny=y+dy*speed*dt/steps;
    if(freeAt(nx,y))x=nx;
    if(freeAt(x,ny))y=ny;
   }
  }else anim=0;
  dash-=dt;hurt-=dt;cool-=dt;
  if(key(KEY_THREE)||key(KEY_FOUR)){
   for(auto& s:state["bag"])if(num(s,"item")== (key(KEY_THREE)?1:2)){action("use",0,num(s,"slot"));break;}
  }
  if(zone()||distance(world["spawns"][num(map()["story"],"dummy")])<420||shot>0){
   bool enough=!zone()||num(state["h"],"mp")>=num(state["stats"],"cost");
   bool skill=enough&&(IsKeyDown(KEY_K)||IsKeyDown(KEY_TWO))&&GetTime()>=skillReady;
   int closest=-1,contact=-1;float range=num(state["stats"],skill?"skillRange":"range");
   for(int i=0;i<int(mobs.size());i++){
    auto& m=mobs[i];if(!m.hp)continue;
    float d=hypotf(m.x-x,m.y-y);
    if(d>=range&&d>=32)continue;
    bool clear=true;
    for(int s=1;clear&&s<d/4;s++){
     float a=x+(m.x-x)*s*4/d,b=y+(m.y-y)*s*4/d;
     for(auto& p:map()["blocks"])if(CheckCollisionPointRec({a,b},{p[0],p[1],p[2],p[3]})){clear=false;break;}
    }
    if(!clear)continue;
    if(d<range){closest=i;range=d;}
    if(zone()&&d<32)contact=i;
   }
   if(shot>0){
    shot-=dt;
    if(shot<=0){if(busy())shot=.001f;else action(magic?"skill":"hit",target);}
   }
   if(!enough&&(key(KEY_K)||key(KEY_TWO)))note("Thiếu năng lượng. Nhấn 4 để dùng bình.");
   if(dash>0)return;
   if(!busy()&&closest>=0&&cool<=0&&(skill||IsKeyDown(KEY_J)||IsKeyDown(KEY_ONE))){
    magic=skill;animate(skill?Cast:Attack,skill?.36f:.26f);media.play(skill?2:0);cool=skill?.65f:num(state["stats"],"delay")*.001f;shot=skill?.23f:.15f;launchX=x;launchY=y;target=closest;face=mobs[target].x>x?1:-1;
   }
   if(contact>=0&&hurt<=0&&dash<=0&&!busy()&&shot<=0&&serverTime()-state["h"].value("last_hit",0.0)>=735){action("hurt",contact);hurt=.94f;}
   if(zone()&&!busy()&&shot<=0&&GetTime()-tick>.24)action("tick");
  }
  
 }
 #include "rooms.inc"
 #include "skill-cards.inc"
 RenderTexture2D terrain{},canvas{};
 int cached=-1;
 #include "biomes.inc"
 void landscape(){
  int ground[]={0x689448,0x2c664c,0x343253,0x302b40,0x36253b,0x43242a};
  int road[]={0xdfaf6a,0x9c8859,0x605b81,0x666578,0x895267,0xa85a3b};
  int light[]={mint,mint,0x7ae2ff,0xc7ae64,0xed639b,0xff9948};
  ClearBackground(col(ground[zone()]));
  floorTiles(zone(),ground[zone()],road[zone()],light[zone()]);
  detailsUnderfoot(zone());
  int l=roomX(),t=roomY(),r=l+(zone()?1600:1280),bottom=t+(zone()?960:720);
  if(zone()>1){
   for(int i=l;i<r;i+=48)for(int j:{t,bottom-30})box(i,j,46,30,ink);
   for(int i=t;i<bottom;i+=48)for(int j:{l,r-30})box(j,i,30,46,ink);
  }else{
   for(int i=l;i<r;i+=50){tree(i,t+(zone()?56:126));tree(i,bottom+32);}
   for(int j=t+80;j<bottom;j+=54){tree(l,j);tree(r,j);}
  }
  int index=0;
  for(auto& p:map()["blocks"]){
   int a=p[0],b=p[1],w=p[2],h=p[3];
   if(w>=3000||h>=1900||a<l||a>=r||b<t||b>=bottom)continue;
   if(zone()>1){
    fortification(a,b,w,h,zone(),light[zone()]);
   }else if(zone()||index++>=5){
    tile(a,b,w,h,0x20463b,10);
    for(int j=44;j<h+44;j+=50)for(int i=24;i<w+20;i+=52){
     int noise=scatter(a+i,b+j)%13;
     tree(a+std::min(w-15,i+noise-6),b+std::min(j+noise,h));
    }
   }else{
    box(a+7,b+12,w+14,h+2,0x537747);
    box(a+w-53,b-65,30,67,0x623633);box(a+w-48,b-62,19,53,0xad6042);
    box(a+w-58,b-70,40,10,0x553741);box(a+w-55,b-70,33,4,0xff9b64);
    box(a-6,b-6,w+12,h+12,0x604137);box(a,b,w,h,0xffd28b);
    for(int i=5;i<w;i+=37)box(a+i,b,7,h,0x935039);
    for(int i=0;i<7;i++){
     box(a-14+i*5,b+44-i*14,w+28-10*i,16,0x793b36);
     int roof=index%3==0?0x327587:index%3==1?0xc6573d:0xa34543;
     box(a-14+i*5,b+44-i*14,w+28-10*i,11,roof);
     for(int k=12+i%2*13;k<w-10*i;k+=27){
      box(a+i*5+k,b+44-i*14,3,11,0x773b38);
      box(a+i*5+k+3,b+44-i*14,18,3,roof+0x20201b);
     }
    }
    box(a,b+60,w,6,0xb66e49);
    box(a+w/2-26,b+h-62,52,62,0x8c4d35);
    box(a+w/2-20,b+h-56,40,56,0x513036);box(a+w/2+7,b+h-27,6,6,gold);
    for(int i:{24,w-56}){box(a+i,b+h-52,32,32,ink);box(a+i+4,b+h-48,24,24,gold);box(a+i+14,b+h-48,4,24,ink);}
    villageTrim(a,b,w,h);
   }
  }
   roomDetails(zone());
   }
 #include "effects.inc"
 void scene(){
  int cx=roomX(),cy=roomY();
  int ox=zone()?std::clamp(int(x)-640,cx,cx+320):0;
  int oy=zone()?std::clamp(int(y)-360,cy,cy+240):0;
  cameraX=ox;cameraY=oy;
  int location=zone()*6+chamber();
  if(cached!=location){
   EndTextureMode();
   BeginTextureMode(terrain);
   BeginMode2D({{0,0},{float(cx),float(cy)},0,1});
   landscape();
   EndMode2D();EndTextureMode();
   BeginTextureMode(canvas);cached=location;
  }
  ClearBackground(col(0x111825));
  float recoil=burst?std::max(0.f,float(impactUntil-GetTime())-.4f)*20:0;
  BeginMode2D({{roundf(recoil*sinf(110*GetTime())),roundf(recoil*cosf(90*GetTime()))},{float(ox),float(oy)},0,1});
  DrawTextureRec(terrain.texture,{0,0,1600,-960},{float(cx),float(cy)},WHITE);
  atmosphere(ox,oy);
  dangerZones();
  auto& tale=map()["story"];
  int ax=tale["npc"][0],ay=tale["npc"][1];
  actor(ax,ay,0,0,1,3,1+zone()%3,0,0,0,0,int(GetTime()*3)%4);
  int signX=zone()?ax+112:ax,signY=zone()?ay-32:ay-100;
  panel(signX-78,signY,156,39);center("E  "+str(tale,"name"),signX,signY+9,18,mint);
  auto& arena=world["spawns"][num(tale,zone()?"boss":"dummy")];
  float bx=arena[0],by=arena[1];
  if(!zone()){
   // Open practice yard. The split rail leaves the paths from the gate clear.
   DrawEllipse(bx,by,166,90,col(0x966039));
   DrawEllipse(bx,by,159,84,col(0xe0b271));
   for(int j=1;j<=3;j++)DrawEllipseLines(bx,by,j*45,j*23,col(0xffdb92));
   for(int side:{-1,1})for(int row:{-1,1}){
    int x0=bx+side*105-58,y0=by+row*81;
    for(int y1:{-18,-6})box(x0,y0+y1,116,7,0x895034);
    for(int dx:{0,54,108}){
     box(x0+dx,y0-27,10,33,0x583426);
     box(x0+dx,y0-27,10,6,0xf0b771);
    }
   }
   center("SÂN TẬP",bx,by+52,20,ink);
  }else{
  DrawEllipseLines(bx,by,265,175,col(gold));
  for(int i=0;i<12;i++){
   float theta=i*PI/6;
   DrawPoly({bx+265*cosf(theta),by+175*sinf(theta)},4,9,45,col(gold));
  }
  }
  entrances();
  if(!zone()){
   stall(map()["buy"],true);
   stall(map()["sell"],false);
   int a=map()["npc"][0],b=map()["npc"][1];actor(a,b,1,int(1.6*sin(GetTime()*3)));
   panel(a-76,b-97,152,42);center("E   Trưởng làng",a,b-86,19,gold);
  }
  {
   for(int i=0;i<int(mobs.size());i++){
    auto& m=mobs[i];if(!m.hp)continue;
    int t=world["spawns"][i][2],maxhp=m.maxhp,offset=t>=6?104:62;
    m.smooth(GetFrameTime());
    if(!zone()){
     int px=int(m.x),py=int(m.y);
     double left=practiceUntil-GetTime();
     int sway=left>0?int(8*left*sin(35*left)):0;
     DrawEllipse(px,py,36,8,Fade(BLACK,.25f));
     box(px-6,py-65,12,66,0x613620);
     px+=sway;
     box(px-51,py-59,102,9,0x723c23);
     for(int sign:{-1,1})for(int j=-2;j<=2;j++)
      box(px+sign*45-5,py-57+j*4,13+abs(j)*3,3,0xffdd73);
     box(px-19,py-66,38,45,0x985330);
     box(px-16,py-64,32,39,0xf0b849);
     for(int r:{15,10,5})DrawCircle(px,py-45,r,col(r==10?cream:0xbb3930));
     box(px-13,py-91,26,24,0xf7ce75);
     for(int a:{-8,5})box(px+a,py-83,4,5,ink);
     box(px-6,py-73,12,2,ink);
     box(px-14,py-105,28,15,0xad6126);
     box(px-24,py-94,48,6,0x66371d);
     panel(px-142,py-145,284,36);
     center("Bù nhìn    J: Đánh    K: Kỹ năng",px,py-136,17,gold);
     if(left>0)center(to_string(practiceDamage)+" sát thương",px,py-174-int(20*(.85-left)),23,ink);
     continue;
    }
    monster(m.drawX,m.drawY,t,int(2*sin(GetTime()*7+i)),m.hp*2<maxhp);
    if(zone()&&chamber()==5&&i==num(tale,"boss"))continue;
    int width=t>=6?144:54;bar(m.drawX-width/2,m.drawY-offset,width,m.hp,maxhp,t>=6?gold:0xf96659);
    center((t>=6?string("TRÙM  "):string(""))+str(state["types"][t],"name"),m.drawX,m.drawY-offset-22,t>=6?20:16,t>=6?gold:cream);
   }
   float nearest=96;string prompt;
   for(auto& d:state["drops"]){
    int px=num(d,"x"),py=num(d,"y");
    int level=py-13+int(3*sin(GetTime()*4));
    DrawEllipse(px,py,10,4,Fade(BLACK,.28f));
    auto item=findRow("items","id",num(d,"item"));
    int tier=item.value("tier",0);
    if(tier){
     int hue=tierColor(tier);
     DrawCircle(px,level,15,col(ink));DrawCircleLines(px,level,15,col(hue));
     if(str(item,"kind")=="weapon"){
      DrawLineEx({float(px-6),float(level+6)},{float(px+7),float(level-7)},4,col(hue));
      DrawLine(px-8,level,px,level+8,WHITE);
     }else{
      box(px-6,level-6,12,14,hue);box(px-10,level-7,20,6,hue);box(px-3,level-7,6,4,ink);
     }
     center("Cấp "+to_string(tier),px,level-35,16,hue);
    }else{
    DrawPoly({float(px),float(level)},4,11,0,col(ink));
    DrawPoly({float(px),float(level)},4,8,0,col(gold));
    box(px-2,level-4,4,4,cream);
    }
    float dist=hypotf(px-x,py-y);
    if(dist<nearest){nearest=dist;prompt="F   "+vi(str(item,"name"))+(tier?"   Cấp "+to_string(tier):"");}
   }
   if(!prompt.empty()){panel(x-165,y+13,330,38);center(prompt,x,y+23,18,gold);}
   if(shot>0)castEffect();
  }
  if(impactUntil>GetTime())strikeEffect();
  if(finisher>GetTime()){
   float f=(finisher-GetTime())/.53f;
   ribbon({x,y-22},{impactX,impactY},15*f,gold,f);
   flare({impactX,impactY},gold,78*f,f);
   center("PHẢN CÔNG",impactX,impactY-135,21,gold);
  }
  motionEffect();
  if(num(state["h"],"dead"))animate(Death);
  else if(dash>0)animate(Dodge);
  else if(GetTime()>hold)animate(anim==0?Idle:running?Run:Walk);
  media.draw(role,motion,GetTime()-motionStart,x,y,face);
  EndMode2D();
  int dim=zone()>=2?96:52;
  DrawRectangleGradientV(0,0,1280,dim,Fade(col(0x170f2b),.38f),BLANK);
  DrawRectangleGradientV(0,720-dim,1280,dim,BLANK,Fade(col(0x130c28),.55f));
  if(GetTime()-arrived<.32)DrawRectangle(0,0,1280,720,Fade(BLACK,1-(GetTime()-arrived)/.32));
 }

 J findRow(string list,string k,int id){
  for(auto& a:state[list])if(num(a,k)==id)return a;
  return J::object();
 }
 void mini(int a,int b,int scale){
  bool full=scale==3;
  auto drawRoom=[&](int n,int l,int t,int w,int h){
   int cx=colOf(n)*1600,cy=rowOf(n)*960;
   int ww=zone()?1600:1280,hh=zone()?960:720;
   auto px=[&](int value){return l+(value-cx)*w/ww;};
   auto py=[&](int value){return t+(value-cy)*h/hh;};
   auto inside=[&](int u,int v){return u>=cx&&u<cx+ww&&v>=cy&&v<cy+hh;};
   bool open=!zone()||unlocked(n);
   tile(l-3,t-3,w+6,h+6,n==chamber()?gold:open?0x79769a:0x403d55);
   box(l,t,w,h,!open?0x24243b:zone()<2?0x357153:zone()==2?0x585880:zone()==3?0x494154:zone()==4?0x7a3c59:0x713832);
   for(auto& p:map()["blocks"]){
    int u=p[0],v=p[1],dx=p[2],dy=p[3];
    if(inside(u,v)&&dx<3000&&dy<1900)box(px(u),py(v),dx*w/ww,dy*h/hh,0x1d293d);
   }
   auto mark=[&](J& p,int c,string label){
    int u=p[0],v=p[1];if(!inside(u,v))return;
    int xx=px(u),yy=py(v);
    DrawPoly({float(xx),float(yy)},4,full?7:4,0,col(c));
    if(full&&!zone()&&!label.empty()){
     int width=widthOf(label,16)+12;
     int middle=std::clamp(xx,l+width/2,l+w-width/2);
     tile(middle-width/2,yy-30,width,24,ink);center(label,middle,yy-26,16,c);
    }
   };
   mark(map()["gate"],0x86e7ff,"Rừng Xanh");
   if(map().contains("next"))mark(map()["next"],0xf38be8,"");
   if(!zone()){
    mark(map()["npc"],gold,"Trưởng làng");mark(map()["buy"],0x82d3ff,"An / Mua");
    mark(map()["sell"],0xff93b7,"Bình / Bán");
   }
   mark(map()["story"]["npc"],mint,str(map()["story"],"name"));
   if(zone())for(int i=0;i<int(world["links"].size());i++){
    if(i==7&&!won())continue;
    auto& edge=world["links"][i];if(edge[0]!=n&&edge[1]!=n)continue;
    int k=edge[0]==n?2:4;
    int u=px(edge[k]),v=py(edge[k+1]),to=edge[k==2?1:0];
    box(u-3,v-3,7,7,unlocked(to)?gold:0x9992a9);
   }
   if(zone()&&open)for(auto& m:mobs)if(m.hp&&inside(m.x,m.y))box(px(m.x)-2,py(m.y)-2,4,4,0xff7b72);
   mark(world["spawns"][num(map()["story"],zone()?"boss":"dummy")],zone()?0xff49b7:gold,"Sân tập");
   if(n==chamber()){
    DrawCircle(px(x),py(y),6,col(ink));DrawCircle(px(x),py(y),4,WHITE);
   }
   if(zone()&&full){
    string s=roomName(n);
    center(s,l+w/2,t-29,17,open?cream:0xb5a6bf);
    string status=n==5?(won()?"Đã hạ":"Trùm"):!open?"Khóa":n==chamber()?"Bạn ở đây":"Đã mở";
    tile(l+17,t+h-24,w-34,24,ink);
    center(status+"   /   Cấp "+to_string(levelFor(n)),l+w/2,t+h-21,15,n==chamber()?gold:open?mint:0xbeb6cd);
   }
  };
  if(!full){drawRoom(chamber(),a+2,b+2,156,92);return;}
  if(!zone()){drawRoom(0,356,182,568,320);return;}
  for(int j=0;j<2;j++)box(338,239+j*184,596,6,0xb6835b);
  for(int i=0;i<3;i++)box(393+242*i,270,6,122,0xb6835b);
  for(int n=0;n<6;n++)drawRoom(n,298+242*colOf(n),195+184*rowOf(n),198,127);
 }
 int tierColor(int t){
  static const int palette[]={cream,0xcdd6e0,0x75ed95,0x68caff,0xd698ff,0xffb54a,0xff6872};
  return palette[std::clamp(t,0,6)];
 }
 bool inventoryTile(const J& item,int qty,int a,int b,bool selected,int slotId){
  bool worn=slotId>=40&&slotId<48;
  bool empty=item.empty();
  int w=worn?170:82;
  int tier=item.value("tier",0);
  bool over=!blocked&&hover(a,b,w,39);
  int rim=selected?gold:over?cream:tier?tierColor(tier):0x524d71;
  tile(a,b,w,39,rim);tile(a+2,b+2,w-4,35,selected?0x674539:over?0x463d60:0x201e39);
  if(worn){
   string name=vi(world["slots"][slotId-40]);
   txt(name,a+12,b+10,16,empty?0xb3a7c7:cream);
  }
  if(!empty){
   string kind=str(item,"kind");
   int symbol=kind=="weapon"?Blade:kind=="armor"?Shield:kind=="boots"?Boot:kind=="head"?Person:kind=="offhand"?Shield:
     num(item,"id")==1?Heart:num(item,"id")==2?Bolt:Gem;
   int hue=tier?tierColor(tier):symbol==Heart?0xff7885:symbol==Bolt?0x78bcff:mint;
   glyph(symbol,a+(worn?108:23),b+19,hue);
   string tag=tier?"C"+to_string(tier):"x"+to_string(qty);
   center(tag,a+w-25,b+10,17,cream);
  }else if(!worn)box(a+38,b+18,6,3,0x413c5e);
  return over&&IsMouseButtonPressed(0);
 }
 void describe(J& item,int qty,int y){
  int t=item.value("tier",0);
  string kind=str(item,"kind"),stat=kind=="weapon"?" công":kind=="armor"?" thủ":" "+vi(kind);
  string text=vi(str(item,"name"))+" x"+to_string(qty);
  if(t)text+="   Cấp "+to_string(t);
  text+="   +"+to_string(num(item,"bonus"))+stat;
  if(t>num(state["h"],"lvl"))text+="   Chưa đủ cấp";
  if(kind=="armor"&&t<=num(state["h"],"lvl")){
   int def=num(state["stats"],"defense");
   int base=def-bodyArmor.value("bonus",0);
   bool worn=menu=="Bag"&&slot==41;
   text+=(worn?"   Tháo":"   Mặc")+string("   Thủ ")+to_string(def)+" -> "+to_string(base+(worn?0:num(item,"bonus")));
  }
  center(text,640,y,18,tierColor(t));
 }
 #include "equipment.inc"
 void hud(){
  auto& h=state["h"];int lvl=num(h,"lvl");
  panel(16,16,328,118);actor(55,99,0,0,1,4,role,media.armor,media.held,0,media.glow);
  txt(str(h,"name")+"   Cấp "+to_string(lvl),92,32,20,gold);
  meters(h,lvl);duelHud();
  panel(1090,16,174,146);mini(1097,24,10);center(vi(str(state["regions"][zone()],"name")),1177,130,14);
  panel(1110,172,154,42);glyph(Coin,1134,193,gold);center(to_string(num(h,"gold"))+" vàng",1200,182,18,gold);
  auto& tale=map()["story"];
  int chapter=state["story"].value("chapter",0),stage=state["story"].value("stage",0);
  string guide=str(tale,"name");
  string bossName=zone()?str(state["types"][world["spawns"][num(tale,"boss")][2].get<int>()],"name"):"";
  string objective=chapter>=6?"Đã hoàn thành cốt truyện":chapter!=zone()?"Đến "+vi(str(state["regions"][chapter],"name")):
    stage==1?(zone()?"Hạ "+bossName+"  (đông nam)":string("Đánh bù nhìn ở sân tập")):(stage==2?"Về gặp ":"Gặp ")+guide;
  panel(16,146,350,42);glyph(MapPin,38,167,mint);txt(objective,57,158,16,mint);
  int row=1;
  for(auto& p:state["progress"])if(row<5&&!num(p,"claimed")){
   auto t=findRow("quests","id",num(p,"quest"));
   string s=vi(str(t,"name"))+"  "+to_string(num(p,"kills"))+"/"+to_string(num(t,"goal"));
   panel(16,146+row*40,307,38);txt(s,30,156+row*40,17);row++;
  }


  if(menu!=lastMenu){category=0;lastMenu=menu;openedAt=GetTime();focusCard=0;}
  if(menu.empty()&&!offline)return;
  float ease=expf(-18.f*(GetTime()-openedAt));
  DrawRectangle(0,0,1280,720,Fade(col(0x08051b),.64f-.25f*ease));
  BeginMode2D({{0,float(int(16*ease))},{0,0},0,1});
  dialog(h,lvl,tale,chapter,stage,guide,bossName);
  EndMode2D();
 }
 void dialog(J& h,int lvl,J& tale,int chapter,int stage,const string& guide,const string& bossName){
  panel(254,88,772,544);
  center(offline?"Mất kết nối":menu=="Shop"?"An - Mua đồ":menu=="Sell"?"Bình - Bán đồ":vi(menu),640,112,30,gold);
  if(offline){
   center("Chưa xác nhận lưu. Hãy tải bản lưu gần nhất từ máy chủ.",640,270);
   if(button("Kết nối lại",465,344,350))request("load",heroPath);
   if(button("Thoát và bỏ qua lưu",465,400,350))quit=true;
   return;
  }
  if(menu=="Fallen"){
   if(button("Hồi sinh tại làng",460,350,360))action("respawn");
   return;
  }
  int emblem=menu=="Map"?Chart:menu=="Hero"?Person:menu=="Thẻ kỹ năng"?Stack:menu=="Talents"?Bolt:menu=="Bag"?Pack:menu=="Lõi nâng cấp"?Gem:menu=="Pause"?SoundMark:menu=="Shop"||menu=="Sell"?Coin:Book;
  if(menu!="Bag"&&menu!="Vault")for(int dir:{-1,1})glyph(Star,640+dir*175,128,0xd59f6e,1);
  glyph(emblem,640,88,gold,3);
  if(button("X",950,110,46)){menu="";return;}
  if(menu=="Thẻ kỹ năng"){cardMenu();return;}
  if(menu=="Lõi nâng cấp"){coreMenu();return;}
  if(menu=="Pause"){
   if(button("R   Về đầu vùng nếu bị kẹt",459,577,362,34)){action("rescue");return;}
   center("WASD di chuyển   Shift chạy   Phím cách lướt   Giữ J hoặc K để đánh",640,202);
   if(button("Chơi tiếp",455,266,370,44,true,Play))menu="";
   if(button("Lưu và đổi nhân vật",455,332,370,44,false,Person))action("leave");
   if(button("Lưu và thoát",455,398,370,44,false,Door)){closing=true;action("exit");}
   if(button(media.music?"Nhạc đang bật":"Nhạc đang tắt",448,473,154))media.music=!media.music;
   if(button("-",624,473,48))media.volume=std::max(0.f,media.volume-.1f);
   center(to_string(int(media.volume*100))+"%",726,483);
   if(button("+",774,473,48))media.volume=std::min(1.f,media.volume+.1f);
   if(media.audio)SetMasterVolume(media.volume);
   center("F11   Bật hoặc tắt toàn màn hình",640,547,18,mint);
  }else if(menu=="Map"){
   mini(373,193,3);
   center(zone()?"Vàng là lối mở   /   Hồng là trùm   /   Trắng là bạn":"Chọn hướng theo tên địa điểm. Đến gần rồi nhấn E.",640,537,18);
   center(zone()?(won()?"Đường tắt ở góc đông bắc khu đầu dẫn thẳng tới phòng trùm.":"Hạ hai quái khác nhau mỗi khu. Chọn nhánh phải hoặc dưới."):"Gặp Mira để nhận nhiệm vụ đầu tiên.",640,571,17,mint);
  }else if(menu=="Victory"){
   center("Bạn đã hạ Dragon!",640,272,36,gold);
   center("Đã vượt qua Đền Rồng. Hành trình vẫn tiếp diễn.",640,356);
   if(button("Tiếp tục",480,446,320))menu="";
  }else if(menu=="Talents"){
   center("Điểm kỹ năng   "+to_string(num(h,"points"))+"    /    Mỗi cấp nhận 2 điểm",640,166,20,mint);
   int learned=num(h,"talents");
   for(int i=0;i<5;i++){
    auto& s=world["skills"][i];int prereq=s[1],a=212+72*i;
    string status=learned&(1<<i)?"Đã học":(learned&prereq)==prereq?"Mở khóa":i==2?"Cần Tập trung":i==3?"Cần Phòng vệ":"Cuồng nộ + Dòng chảy";
    int ids[]={Eye,Shield,Blade,Gem,Flame};
    glyph(ids[i],299,a+20,learned&(1<<i)?mint:gold);
    txt(vi(s[0]),321,a+9,20,gold);txt(vi(s[2]),476,a+10,18);
    if(button(status,782,a,193,40,status=="Đã học")&&status=="Mở khóa")action("learn",i);
   }
  }else if(menu=="Hero"){
   int atk=num(state["stats"],"attack"),def=num(state["stats"],"defense");
   media.draw(role,Idle,GetTime(),640,278,1,2);
   center(vi(str(h,"role_name"))+"    "+vi(world["classes"][role][6]),640,306,22,mint);
   center("Máu "+to_string(num(h,"hp"))+" / "+to_string(num(state["stats"],"maxHp"))+"      Năng lượng "+to_string(num(h,"mp"))+" / 60      Kinh nghiệm "+to_string(num(h,"xp"))+" / "+to_string(100*lvl),640,356);
   center("Tấn công "+to_string(atk)+"      Phòng thủ "+to_string(def)+"      Chí mạng "+to_string(num(state["stats"],"crit"))+"%",640,404);
   center(bodyArmor.empty()?"Chưa mặc giáp":vi(str(bodyArmor,"name"))+"   +"+to_string(num(bodyArmor,"bonus"))+" thủ",640,440,19,tierColor(bodyArmor.value("tier",0)));
   auto& st=state["stats"];
   center(weaponLabel(num(st,"type"))+"   /   Tầm đánh "+to_string(num(st,"range"))+"   /   Nhịp đánh "+to_string(num(st,"delay"))+" ms   /   Tầm kỹ năng "+to_string(num(st,"skillRange")),640,551,18,mint);
   center(world["traits"][role],640,586,17,cream);
   if(button("Sức mạnh +1    ("+to_string(num(h,"points"))+" điểm)",460,474,360))action("power");
  }else if(menu=="Story"){
   center("Chương "+to_string(zone()+1)+"   /   "+vi(str(tale,"title")),640,175,26,gold);
   actor(640,284,0,0,1,5,1+zone()%3);
   center(guide,640,304,22,mint);
   if(chapter<zone()){
    center("Đến gặp "+str(world["maps"][chapter]["story"],"name")+" tại "+vi(str(state["regions"][chapter],"name")),640,380);
   }else if(chapter>zone()){
    center(vi(str(tale,"end")),640,369);
    center("Đã hoàn thành chương",640,423,22,mint);
   }else{
    center(vi(str(tale,"intro")),640,350,19);
    center(vi(str(tale,"mission")),640,384,19);
    center(to_string(num(tale,"xp"))+" KN     "+to_string(num(tale,"gold"))+" vàng",640,435,21,gold);
    if(stage==1)center(zone()?"Tìm "+bossName+" ở dấu hồng (M)":string("Nhấn J hoặc K tại dấu cam (M)"),640,495,21,mint);
    else if(button(stage==0?"E   Nhận nhiệm vụ":"E   Nhận thưởng",465,482,350))action(stage==0?"storyStart":"storyClaim",zone());
   }
   if(button("Quay lại",465,551,350))menu="";
  }else if(menu=="Keeper"){
   actor(640,270,1,0,1,6);center("An bán đồ ở phía tây. Bình thu mua đồ ở phía đông.",640,304);
   int a=350;
   for(string s:{"Quests","Heal"}){
    if(button(vi(s),465,a,350)){if(s=="Heal")action("heal");else menu=s;}
    a+=56;
   }
  }else if(menu=="Quests"){
   if(button("<",302,110,55))page=std::max(0,page-1);
   if(button(">",370,110,55)&&(page+1)*5<int(state["quests"].size()))page++;
   for(int i=0;i<5&&page*5+i<int(state["quests"].size());i++){
    auto& q=state["quests"][page*5+i];int id=num(q,"id"),t=num(q,"target"),a=175+78*i;
    auto p=findRow("progress","quest",id);
    txt(vi(str(q,"name")),296,a,22,gold);
    txt((t<0?string("Quái bất kỳ"):str(state["types"][t],"name"))+"  "+to_string(p.value("kills",0))+"/"+to_string(num(q,"goal"))+"     "+to_string(num(q,"xp"))+" KN    "+to_string(num(q,"gold"))+" vàng",296,a+28,18);
    if(p.value("claimed",0))txt("Đã nhận",827,a+16,19,mint);
    else if(button(p.empty()?"Nhận":"Nhận thưởng",794,a,178))action(p.empty()?"accept":"claim",id);
   }
   center("Gặp trưởng làng để nhận nhiệm vụ và phần thưởng",640,580,18,mint);
  }else if(menu=="Shop"){
   int a=177,n=0;for(auto& i:state["items"])if(num(i,"available")){
    if(n++/5!=page)continue;
    txt(vi(str(i,"name"))+"   +"+to_string(num(i,"bonus"))+"  "+vi(str(i,"kind")),300,a+10);
    if(button("Mua  "+to_string(num(i,"price"))+" vàng",782,a,182))action("buy",num(i,"id"));
    a+=65;
   }
   if(button("Trước",303,530,130))page=std::max(0,page-1);
   center("Muốn bán đồ, hãy gặp Bình.",640,540,18,mint);
   if(button("Sau",846,530,130)&&n>5*(page+1))page++;
   center(to_string(num(h,"gold"))+" vàng",640,586,18,gold);
  }else if(menu=="Vault"){
   if(button("Túi đồ (I)",296,109,146)){menu="Bag";moveFrom=-1;return;}
   center(to_string(state["vault"].size())+" / 40 ô     C = Cấp trang bị    x = Số lượng",640,171,18,mint);
   for(int i=0;i<40;i++){
    auto v=findRow("vault","slot",48+i);
    int a=291+i%8*88,b=216+i/8*48;
    auto item=v.empty()?J::object():findRow("items","id",num(v,"item"));
    if(inventoryTile(item,v.value("qty",0),a,b,vaultSlot==48+i,48+i))vaultSlot=48+i;
    if(item.value("tier",0))box(a+3,b+35,76,3,tierColor(num(item,"tier")));
   }
   auto v=findRow("vault","slot",vaultSlot);
   if(!v.empty()){
    auto item=findRow("items","id",num(v,"item"));
    describe(item,num(v,"qty"),484);
    if(button("Lấy cả chồng",465,545,350))action("withdraw",0,vaultSlot);
   }else center("Mở túi (I), chọn vật phẩm rồi nhấn Gửi kho.",640,510,20,gold);
  }else if(menu=="Bag")bagPanel();
  else if(menu=="Sell"){
   if(button("Sắp xếp",290,109,112))action("sort");
   center("Chọn món trong túi. Bình mua lại với nửa giá gốc.",640,436,19,mint);
   for(int i=0;i<40;i++){
    auto s=findRow("bag","slot",i),item=gearAt(i);
    if(inventoryTile(item,s.value("qty",0),291+i%8*88,162+i/8*48,slot==i,i))slot=i;
   }
   auto s=findRow("bag","slot",slot);
   if(!s.empty()&&slot<40){
    auto i=gearAt(slot);describe(i,num(s,"qty"),515);
    if(button("Bán một món   "+to_string(num(i,"price")/2)+" vàng",470,550,340))action("sell",0,slot);
   }
  }
 }
 void frame(){
  poll();blocked=busy();media.update(screen=="game"?zone():0);
  if(screen=="game"){
   if(closing&&!busy()){if(num(state["h"],"dead"))quit=true;else action("exit");}
   update(std::min(GetFrameTime(),.033f));scene();hud();
  }else{
   if(media.armor||media.held!=-1){media.held=-1;media.glow=0;EndTextureMode();media.bake(0);BeginTextureMode(canvas);}
   accounts();
  }
  if((busy()&&task!="tick")||GetTime()<notice){
   panel(344,4,592,40);center(busy()&&task!="tick"?"Đang đồng bộ...":message,640,14,16,gold);
  }
 }
};
void renderGame(Game& game){
 auto canvas=game.canvas;
  float scale=std::max(.01f,std::min(GetScreenWidth()/1280.f,GetScreenHeight()/720.f));
  int a=(GetScreenWidth()-1280*scale)/2,b=(GetScreenHeight()-720*scale)/2;
  SetMouseOffset(-a,-b);SetMouseScale(1/scale,1/scale);
  BeginTextureMode(canvas);ClearBackground(col(ink));game.frame();EndTextureMode();
  BeginDrawing();ClearBackground(BLACK);DrawTexturePro(canvas.texture,{0,0,1280,-720},{float(a),float(b),1280*scale,720*scale},{0,0},0,WHITE);EndDrawing();
}
#ifdef __EMSCRIPTEN__
void browserFrame(void* ptr){
 auto& game=*static_cast<Game*>(ptr);
 renderGame(game);
 if(game.quit){game.quit=false;game.go("login");game.request("logout","auth/logout",J::object());}
}
int main(){
 InitWindow(1280,720,"PixelQuest");SetExitKey(KEY_NULL);initVietnamese();
 static Game game;
 game.loadSunset();game.media.init();game.canvas=LoadRenderTexture(1280,720);game.terrain=LoadRenderTexture(1600,960);
 game.world=J::parse(
 #include "world.inc"
 );
 emscripten_set_main_loop_arg(browserFrame,&game,0,true);
}
#else
#include "gallery.inc"
int main(int argc,char** argv){
 bool smoke=argc>1&&string(argv[1])=="--smoke";
 curl_global_init(CURL_GLOBAL_DEFAULT);
 SetConfigFlags(FLAG_WINDOW_RESIZABLE);
 InitWindow(1280,720,"PixelQuest | Con đường Hổ Phách");SetExitKey(KEY_NULL);initVietnamese();SetTargetFPS(60);
 auto canvas=LoadRenderTexture(1280,720);
 {
 Game game;game.loadSunset();game.media.init();game.canvas=canvas;game.terrain=LoadRenderTexture(1600,960);
 std::ifstream file(std::filesystem::u8path(string(GetApplicationDirectory())+"world.json"));
 if(!(file>>game.world))return 2;
 if(argc>1&&string(argv[1])=="--gallery"){renderGallery(game);game.quit=true;}
 int frames=0;double started=GetTime();
 bool integration=smoke&&getenv("PQ_SMOKE_PASSWORD");
 if(integration)game.request("login","auth/login",{{"identifier","tester"},{"password",getenv("PQ_SMOKE_PASSWORD")}});
 while(!game.quit){
  if(WindowShouldClose()){
   if(game.screen!="game"||game.offline)break;
   game.closing=true;
  }
  if(key(KEY_F11))ToggleBorderlessWindowed();
  renderGame(game);
  if(integration&&!game.busy()){
   if(game.screen=="heroes"){game.heroPath="characters/"+to_string(num(game.heroes[0],"id"));game.request("load",game.heroPath);}
   else if(game.screen!="game"){std::cerr<<"Client login failed "<<game.message;return 3;}
   else if(frames==1){game.x=456;game.y=495;}
   else if(frames==5)game.menu="Hero";
   else if(frames==10)game.menu="";
   else if(frames==15){game.x=565;game.y=554;game.queuedInteract=true;}
   else if(frames==18&&num(game.state["story"],"stage")==0){
    if(game.menu!="Story")return 5;
    game.action("storyStart",0);
   }
   else if(frames==22){
    if(num(game.state["story"],"stage")!=1)return 6;
    game.x=920;game.y=554;
   }
   else if(frames==24&&num(game.state["story"],"stage")==1)game.action("hit",num(game.map()["story"],"dummy"));
   else if(frames==30)game.menu="Bag";
   else if(frames==32){game.menu="";game.x=242;game.y=394;game.queuedInteract=true;}
   else if(frames==34&&game.menu!="Shop")return 9;
   else if(frames==36){game.menu="";game.x=865;game.y=381;game.queuedInteract=true;}
   else if(frames==38&&game.menu!="Sell")return 10;
   else if(frames==40)game.menu="Vault";
   else if(frames==45)game.menu="Quests";
   else if(frames==50)game.menu="Thẻ kỹ năng";
   else if(frames==60)game.menu="Lõi nâng cấp";
   else if(frames==70&&game.zone()==0){game.menu="";game.x=1192;game.y=380;game.action("portal");}
   else if(frames==71){if(game.zone()!=1)return 4;game.menu="Map";}
   else if(frames==100)game.menu="";
   else if(frames==102&&game.chamber()==0){game.x=1480;game.y=210;game.action("passage",0);}
   else if(frames==104&&game.chamber()!=1)return 7;
   else if(frames==106&&game.chamber()==1)game.action("rescue");
   else if(frames==108&&game.chamber()!=0)return 8;
   else if(frames==109)game.arrived=0;
  }
  if(smoke&&!game.busy()&&((integration&&(frames==8||frames==31||frames==58||frames==65||frames==99))||frames==12||frames==28||frames==110)){
   Image capture=LoadImageFromTexture(canvas.texture);ImageFlipVertical(&capture);
   ExportImage(capture,frames==31?".deps/ui-bag.png":frames==58?".deps/ui-cards.png":frames==65?".deps/cores.png":frames==99?".deps/room-map.png":frames==8?".deps/armor.png":frames==28?".deps/training-yard.png":frames==110?"forest.png":"preview.png");UnloadImage(capture);
  }
  if(smoke&&frames==115)started=GetTime();
  if(smoke&&(frames>=115||!game.busy())&&++frames==295){std::cout<<"FPS "<<180/(GetTime()-started)<<std::endl;break;}
 }
 UnloadTexture(game.sunset);game.media.close();UnloadRenderTexture(game.terrain);
 }
 UnloadRenderTexture(canvas);UnloadFont(uiFont);CloseWindow();curl_global_cleanup();
}
#endif
