#include "media.hpp"
#include <filesystem>
#include <vector>
#include <iostream>
struct Mob {
 float x,y;
 int hp;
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
 bool running=false,queuedInteract=false;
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
 void go(string page){screen=page;field=0;for(auto& f:fields)f.clear();menu="";moveFrom=-1;}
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
  if(tint!=media.armor){
   EndTextureMode();media.bake(tint);BeginTextureMode(canvas);
  }
  auto& h=state["h"];
  clock=GetTime();tick=clock;
  for(int i=0;i<4;i++)if(world["classes"][i][0]==h["role_name"])role=i;
  if(reset){
   queuedInteract=false;
   x=num(h,"x");y=num(h,"y");mobs.clear();shot=dash=hurt=cool=0;stamina=100;
   for(auto& p:world["spawns"])mobs.push_back({p[0],p[1],0,0});
   menu="";moveFrom=-1;
  }
  for(auto& v:state["mobs"]){
   auto& m=mobs.at(num(v,"spawn_id"));
   bool resetPose=!m.hp||reset;
   m.hp=num(v,"hp");m.x=v["x"];m.y=v["y"];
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
   if(!data.contains("vault")){note("Khởi động lại máy chủ để cập nhật thế giới");go("login");return;}
   bool victory=task!="load"&&num(data["h"],"victory")&& !num(state["h"],"victory");
   int previousArmor=bodyArmor.value("id",0);
   state=data;screen="game";sync(task=="load"||task=="portal"||task=="respawn");
   if(victory){menu="Victory";media.play(4);}
   if((task=="use"||task=="unequip")&&previousArmor!=bodyArmor.value("id",0)){
    note((bodyArmor.empty()?string("Đã tháo giáp"):vi(str(bodyArmor,"name")))+"   Thủ "+to_string(num(state["stats"],"defense")));
    media.play(4);
   }else if(task=="use"){animate(Drink,.4f);media.play(5);}
   if(task=="claim"||task=="learn"||task=="pickup"||task=="buy")media.play(4);
   if(task=="hurt"){media.play(3);animate(Hurt,.23f);}
   if(task=="leave")request("list","characters");
   if(task=="exit")quit=true;
   if(!zone()&&num(state,"damage")){practiceDamage=num(state,"damage");practiceUntil=GetTime()+.85;}
   else if(num(state,"damage"))note(to_string(num(state,"damage"))+" sát thương"+(num(state,"loot")?"   +"+to_string(num(state,"loot"))+" vàng   +KN":""));
   if(task=="pickup")note("+1 "+vi(state.value("lootName","vật phẩm")));
   if(num(state,"loot"))note(state.value("lootName","").empty()?"Đã đầy, hãy nhặt bớt vật phẩm":"Rơi ra: "+vi(str(state,"lootName"))+"   +"+to_string(num(state,"loot"))+" vàng");
   if(task=="deposit"||task=="withdraw"){moveFrom=-1;media.play(4);note(task=="deposit"?"Đã gửi vào kho (B)":"Đã chuyển về túi (I)");}
   if(task=="storyStart"){menu="";note(zone()?"Đã nhận nhiệm vụ. Nhấn M để tìm trùm":"Sân tập ở phía nam cổng rừng");}
   if(task=="storyClaim"){media.play(4);note("Đã nhận thưởng chương!");}
   if(task=="claim")note("Đã nhận thưởng!");
   if(task=="buy"||task=="sell")note("Số dư: "+to_string(num(state["h"],"gold"))+" vàng");
   if(task=="heal")note("Đã hồi đầy máu và năng lượng");
   if(task=="save")note("Đã lưu tiến trình");
  }
 }
 void backdrop(){
  for(int i=0;i<36;i++)box(0,i*20,1280,20,0x202443+0x030201*i);
  DrawCircle(228,196,85,col(0xffda85));
  for(int i=0;i<80;i++)box((i*119)%1280,(i*i*17)%270,3,3,cream);
  for(int layer=0;layer<3;layer++)for(int i=0;i<1280;i+=12){
   int b=310+layer*90+65*sin(i*.009+layer*2)+28*sin(i*.022);
   box(i,b,12,720-b,layer==0?0x594665:layer==1?0x353c59:0x1c3041);
  }
  for(int i=0;i<18;i++)tree(i*80,590+(i%3)*32,2);
  box(0,620,1280,100,0x183735);
  for(int i=0;i<180;i++)box(i*137%1280,616+i*23%104,12,4,0x2e5d48);
  tree(46,674,4);tree(1220,700,4);actor(250,646,0,int(sin(GetTime()*3)*3),1,8);
  center("PIXELQUEST",644,49,68,ink);center("PIXELQUEST",640,44,68,gold);
  center("CON ĐƯỜNG HỔ PHÁCH",640,122,18);
 }
 void accounts(){
  backdrop();panel(404,165,472,504);
  if(screen=="heroes"){
   center("Chọn nhân vật",640,200,30,gold);
   int n=0;
   for(auto& h:heroes){
    int a=265+n++*70;
    if((key(KEY_ENTER)&&n==1&&!busy())||button(str(h,"name").substr(0,11)+"   "+vi(str(h,"role_name"))+"  "+to_string(num(h,"lvl")),439,a,282,52)){
     heroPath="characters/"+to_string(num(h,"id"));request("load",heroPath);
    }
    if(button("Xóa",731,a,108,52)){selectedName=str(h,"name");heroPath="characters/"+to_string(num(h,"id"));go("delete");}
   }
   if(n<3&&button("+ Tạo nhân vật",442,495,396,47,true))go("create");
   if(button("Đăng xuất",442,571,396))request("logout","auth/logout",J::object());
   return;
  }
  bool reg=screen=="register",login=screen=="login",del=screen=="delete";
  int count=reg?4:login?2:1;
  string label=reg?"Đăng ký":login?"Đăng nhập":del?"Xóa "+selectedName:"Tạo nhân vật";
  center(label,640,193,28,gold);
  string names[]={login?"Tên đăng nhập hoặc thư điện tử":del?"Nhập tên nhân vật để xác nhận":reg?"Tên đăng nhập":"Tên nhân vật",reg?"Thư điện tử":"Mật khẩu","Mật khẩu","Nhập lại mật khẩu"};
  if(!busy()){
   if(key(KEY_TAB))field=(field+1)%count;
   int ch;while((ch=GetCharPressed()))if(ch>=33&&ch<=126&&fields[field].size()<64)fields[field]+=char(ch);
   if((key(KEY_BACKSPACE)||IsKeyPressedRepeat(KEY_BACKSPACE))&&fields[field].size())fields[field].pop_back();
  }
  for(int i=0;i<count;i++){
   int a=238+i*75;
   txt(names[i],445,a,18,mint);
   if(hover(444,a+22,392,40)&&IsMouseButtonPressed(0))field=i;
   box(444,a+22,392,40,i==field?gold:blue);box(446,a+24,388,36,blue);
   string s=(login&&i==1)||(reg&&i>=2)?string(fields[i].size(),'*'):fields[i];
   while(widthOf(s,20)>355)s.erase(0,1);
   txt(s+(field==i&&int(GetTime()*2)%2?"_":""),455,a+32);
  }
  if(login)center("WASD  Di chuyển     E  Trò chuyện     J  Đánh",640,455,18,mint);
  if(count==1){
   media.draw(role,Idle,GetTime(),640,415,1,2);
   if(!del){
    if(key(KEY_LEFT))role=(role+3)%4;
    if(key(KEY_RIGHT))role=(role+1)%4;
    for(int i=0;i<4;i++)if(button(vi(world["classes"][i][0]),420+110*i,435,105,39,role==i))role=i;
    center(vi(world["classes"][role][6]),640,496,20,mint);
   }
  }
  if(button(label,444,547,392,43,true)||(!busy()&&key(KEY_ENTER))){
   if(reg)request("register","auth/register",{{"username",fields[0]},{"email",fields[1]},{"password",fields[2]},{"confirm",fields[3]}});
   else if(login)request("login","auth/login",{{"identifier",fields[0]},{"password",fields[1]}});
   else if(del)request("list",heroPath,{{"confirm",fields[0]}},"DELETE");
   else request("list","characters",{{"name",fields[0]},{"class",world["classes"][role][0]}});
  }
  if(button(login?"Đăng ký":"Quay lại",444,603,392))go(login?"register":reg?"login":"heroes");
 }

 int zone(){return num(state["h"],"zone");}
 J& map(){return world["maps"][zone()];}
 float distance(J& p){return hypotf(x-p[0].get<float>(),y-p[1].get<float>());}
 bool freeAt(float a,float b){
  if(a<32||a>3168||b<32||b>1888)return false;
  for(auto& p:map()["blocks"]){
   float l=p[0],t=p[1];
   if(a>l-12&&a<l+p[2].get<int>()+12&&b>t-12&&b<t+p[3].get<int>()+12)return false;
  }
  return true;
 }
 J& type(int i){return world["types"][world["spawns"][i][2].get<int>()];}
 void update(float dt){
  if(offline||closing||num(state["h"],"dead"))return;
  if(!busy()&&GetTime()-saved>30&&shot<=0){action("save");return;}
  if(menu=="Story"&&key(KEY_E)&&!busy()){
   auto& story=state["story"];int stage=num(story,"stage");
   if(num(story,"chapter")==zone()&&stage!=1)action(stage==0?"storyStart":"storyClaim",zone());
   else menu="";
   return;
  }
  if(key(KEY_ESCAPE)){moveFrom=-1;menu=menu.empty()?"Pause":"";return;}
  for(auto [k,s]:std::vector<std::pair<int,string>>{{KEY_I,"Bag"},{KEY_B,"Vault"},{KEY_C,"Hero"},{KEY_T,"Talents"},{KEY_M,"Map"},{KEY_Q,"Quests"}})
   if(key(k)){page=0;menu=menu==s?"":s;}
  if(menu.size()){if(menu!="Bag")moveFrom=-1;return;}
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
   if(distance(map()["gate"])<84||(map().contains("next")&&distance(map()["next"])<84)){action("portal");return;}
   if(!zone()&&distance(map()["npc"])<108){moveFrom=-1;page=0;animate(Talk,.8f);media.play(0);menu="Keeper";return;}
   if(distance(map()["story"]["npc"])<106){animate(Talk,.8f);media.play(0);menu="Story";return;}
   note("Đến gần người hướng dẫn hoặc cổng. Nhấn M để xem bản đồ");
  }
  if(busy()&&(task=="portal"||task=="leave"||task=="exit"))return;
  float a=IsKeyDown(KEY_D)-IsKeyDown(KEY_A),b=IsKeyDown(KEY_S)-IsKeyDown(KEY_W),len=hypotf(a,b);
  if(len){dx=a/len;dy=b/len;if(a)face=a>0?1:-1;}
  if(key(KEY_SPACE)&&stamina>=25&&dash<=0){media.play(1);dash=.16f;stamina-=25;}
  bool run=len&&IsKeyDown(KEY_LEFT_SHIFT)&&stamina>1;
  running=run;float speed=dash>0?635:num(state["stats"],"speed")*(run?1.55f:1.f);
  stamina=std::clamp(stamina+(run?-23:15)*dt,0.f,100.f);
  if(len||dash>0){
   anim+=dt*speed/18;
   float nx=x+dx*speed*dt,ny=y+dy*speed*dt;
   if(freeAt(nx,y))x=nx;
   if(freeAt(x,ny))y=ny;
  }else anim=0;
  dash-=dt;hurt-=dt;cool-=dt;
  if(key(KEY_THREE)||key(KEY_FOUR)){
   for(auto& s:state["bag"])if(num(s,"item")== (key(KEY_THREE)?1:2)){action("use",0,num(s,"slot"));break;}
  }
  if(zone()||distance(world["spawns"][num(map()["story"],"dummy")])<420||shot>0){
   int closest=-1,contact=-1;float range=num(state["stats"],"range");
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
   bool skill=IsKeyDown(KEY_K)||IsKeyDown(KEY_TWO);
   if(!busy()&&closest>=0&&cool<=0&&(skill||IsKeyDown(KEY_J)||IsKeyDown(KEY_ONE))){
    magic=skill;animate(skill?Cast:Attack,skill?.36f:.26f);media.play(skill?2:0);cool=skill?.82f:.44f;shot=.15f;target=closest;face=mobs[target].x>x?1:-1;
   }
   if(contact>=0&&hurt<=0&&dash<=0&&!busy()&&shot<=0){action("hurt",contact);hurt=.94f;}
   if(zone()&&!busy()&&shot<=0&&GetTime()-tick>.24)action("tick");
  }
  
 }
 RenderTexture2D terrain{},canvas{};
 int cached=-1;
 void landscape(){
  int ground[]={0x73ab58,0x387356,0x474463,0x3e414d,0x473146,0x522e2b};
  int road[]={0xdcb16f,0x95865c,0x706b88,0x666578,0x895267,0xa85a3b};
  int light[]={mint,mint,0x7ae2ff,0xc7ae64,0xed639b,0xff9948};
  ClearBackground(col(ground[zone()]));
  for(int j=0;j<60;j++)for(int i=0;i<100;i++){
   int a=i*32,b=j*32;
   unsigned hash=(i+1)*2654435761u^(j+19)*2246822519u;
   int n=(hash^(hash>>15))%101;
   bool path=abs(a-1984)<54||abs(b-1408)<54||abs(b-464)<58||(!zone()&&(abs(a-640)<46||abs(a-1024)<44));
   if(zone()>1){
    box(a,b,31,30,(path?road[zone()]:ground[zone()])+(n%3)*0x050505);
    if(n<18)box(a+n,b+13,9,3,ground[zone()]-0x060606);
    if(n%33==0){box(a+9,b+4,3,6,light[zone()]);box(a+6,b+7,9,2,light[zone()]);}
    continue;
   }
   if(path){box(a,b,32,32,zone()?0x95865c:0xdcb16f);box(a+n%19,b+n%28,9,4,zone()?0xb6a170:0xc69459);}
   else{
    if(n<20)box(a,b,32,32,zone()?0x367052:0x70a657);
    int c=zone()?0x59a568:0x95c965;
    a+=n%19-7;b+=n*7%17-6;
    if(n%3){box(a+6,b+9,3,7,c);box(a+11,b+12,4,5,c);}
    if(n%9==0){box(a+6,b+7,6,5,n%2?gold:cream);box(a+20,b+18,5,5,cream);}
   }
  }
  if(zone()>1){
   for(int i=0;i<3200;i+=48)for(int j:{0,1894})box(i,j,46,26,ink);
   for(int i=0;i<1920;i+=48)for(int j:{0,3174})box(j,i,26,46,ink);
  }else{
  for(int i=0;i<3200;i+=56){tree(i,48);tree(i,1930);}
  for(int j=80;j<1920;j+=60){tree(0,j);tree(3200,j);}
  }
  int index=0;
  for(auto& p:map()["blocks"]){
   int a=p[0],b=p[1],w=p[2],h=p[3];
   if(zone()>1){
    box(a,b,w,h,ink);
    box(a,b-24,w,h,road[zone()]);
    for(int j=0;j<h-18;j+=20)for(int i=0;i<w-16;i+=32)box(a+i,b+j-24,std::min(w-i,30),18,ground[zone()]+0x141414);
    for(int i:{10,w-30}){box(a+i,b-32,21,h+30,ink);box(a+i+4,b-22,13,h-5,road[zone()]);box(a+i+6,b-14,9,23,light[zone()]);}
   }else if(zone()||index++>=5){
    box(a,b,w,h,0x285343);
    for(int j=46;j<h+45;j+=54)for(int i=24;i<w;i+=52)tree(a+i,b+std::min(j,h));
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
   }
  }
   }
 void scene(){
  int ox=std::clamp(int(x)-640,0,1920),oy=std::clamp(int(y)-360,0,1200);
  if(cached!=zone()){
   EndTextureMode();
   BeginTextureMode(terrain);landscape();EndTextureMode();
   BeginTextureMode(canvas);cached=zone();
  }
  BeginMode2D({{0,0},{float(ox),float(oy)},0,1});
  DrawTextureRec(terrain.texture,{0,0,3200,-1920},{0,0},WHITE);
  auto& tale=map()["story"];
  int ax=tale["npc"][0],ay=tale["npc"][1];
  actor(ax,ay,0,0,1,3,1+zone()%3);
  panel(ax-78,ay-100,156,39);center("E  "+str(tale,"name"),ax,ay-91,18,mint);
  auto& arena=world["spawns"][num(tale,zone()?"boss":"dummy")];
  float bx=arena[0],by=arena[1];
  if(!zone()){
   // Open practice yard. The split rail leaves the paths from the gate clear.
   DrawEllipse(bx,by,223,158,col(0x966039));
   DrawEllipse(bx,by,216,151,col(0xe0b271));
   for(int j=1;j<=3;j++)DrawEllipseLines(bx,by,j*60,j*39,col(0xffdb92));
   for(int side:{-1,1})for(int row:{-1,1}){
    int x0=bx+side*135-58,y0=by+row*126;
    for(int y1:{-18,-6})box(x0,y0+y1,116,7,0x895034);
    for(int dx:{0,54,108}){
     box(x0+dx,y0-27,10,33,0x583426);
     box(x0+dx,y0-27,10,6,0xf0b771);
    }
   }
   center("SÂN TẬP",bx,by+96,20,ink);
  }else{
  DrawEllipseLines(bx,by,265,175,col(gold));
  for(int i=0;i<12;i++){
   float theta=i*PI/6;
   DrawPoly({bx+265*cosf(theta),by+175*sinf(theta)},4,9,45,col(gold));
  }
  }
  int gx=map()["gate"][0],gy=map()["gate"][1];
  for(int i=0;i<2;i++){box(gx-42+i*68,gy-86,16,92,blue);box(gx-45+i*68,gy-86,22,12,cream);}
  box(gx-47,gy-96,94,16,ink);
  for(int i=0;i<9;i++)box(gx-24+6*i,gy-78,6,74,i%2?0x3eb3af:0x5dccbf);
  for(int i=0;i<9;i++)box(gx-24+i*6,gy-int(GetTime()*45+i*17)%76,5,5,cream);
  center(zone()?"E  Trở về":"E  Vào rừng",gx,gy-120,18);
  if(map().contains("next")){
   int a=map()["next"][0],b=map()["next"][1];
   box(a-39,b-87,78,88,ink);box(a-29,b-79,58,80,0x664698);
   for(int i=0;i<8;i++)box(a-28+i*7,b-int(GetTime()*46+i*13)%72,6,6,gold);
   center("E  "+vi(str(state["regions"][zone()+1],"name")),a,b-116,18,gold);
  }
  if(!zone()){
   int a=map()["npc"][0],b=map()["npc"][1];actor(a,b,1);
   panel(a-76,b-97,152,42);center("E   Trưởng làng",a,b-86,19,gold);
  }
  {
   for(int i=0;i<int(mobs.size());i++){
    auto& m=mobs[i];if(!m.hp)continue;
    int t=world["spawns"][i][2],maxhp=num(state["types"][t],"hp"),offset=t>=6?104:62;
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
     panel(px-154,py-149,308,37);
     center("Bù nhìn    J: Đánh    K: Kỹ năng",px,py-140,18,gold);
     if(left>0)center(to_string(practiceDamage)+" sát thương",px,py-175-int(34*(.85-left)),23,ink);
     continue;
    }
    monster(m.drawX,m.drawY,t,int(2*sin(GetTime()*7+i)),m.hp*2<maxhp);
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
   if(shot>0){
    auto& m=mobs[target];float f=1-shot/.15f;
    float a=x+(m.drawX-x)*f,b=y+(m.drawY-y)*f-18;
    if(role==1||role==3)DrawRing({x,y-18},20,25,-90+f*140,60+f*140,16,col(magic?mint:cream));
    else DrawLineEx({a-(m.drawX-x)*.13f,b-(m.drawY-y)*.13f},{a,b},magic?7:4,col(magic?mint:role==2?0xc69aff:gold));
    DrawCircle(a,b,magic?9:4,WHITE);
   }
  }
  if(dash>0)DrawCircle(x,y-15,28,Fade(SKYBLUE,.5f));
  if(num(state["h"],"dead"))animate(Death);
  else if(dash>0)animate(Dodge);
  else if(GetTime()>hold)animate(anim==0?Idle:running?Run:Walk);
  media.draw(role,motion,GetTime()-motionStart,x,y,face);
  EndMode2D();
 }

 J findRow(string list,string k,int id){
  for(auto& a:state[list])if(num(a,k)==id)return a;
  return J::object();
 }
 void mini(int a,int b,int scale){
  scale*=2;box(a,b,3200/scale,1920/scale,zone()?0x285343:0x639a59);
  for(auto& p:map()["blocks"])box(a+p[0].get<int>()/scale,b+p[1].get<int>()/scale,p[2].get<int>()/scale,p[3].get<int>()/scale,blue);
  auto marker=[&](J& p,int c){box(a+p[0].get<int>()/scale-4,b+p[1].get<int>()/scale-4,8,8,c);};
  marker(map()["gate"],0x53f4fa);if(map().contains("next"))marker(map()["next"],0xca82ff);
  if(!zone())marker(map()["npc"],gold);
  marker(map()["story"]["npc"],mint);
  if(zone())for(auto& m:mobs)if(m.hp)box(a+m.x/scale-2,b+m.y/scale-2,5,5,0xff7474);
  auto& boss=world["spawns"][num(map()["story"],zone()?"boss":"dummy")];
  DrawPoly({a+boss[0].get<float>()/scale,b+boss[1].get<float>()/scale},4,scale>10?6:9,0,col(zone()?0xff42bb:0xff922b));
  DrawCircle(a+x/scale,b+y/scale,4,WHITE);
 }
 int tierColor(int t){
  static const int palette[]={cream,0xcdd6e0,0x75ed95,0x68caff,0xd698ff,0xffb54a,0xff6872};
  return palette[std::clamp(t,0,6)];
 }
 string itemLabel(J& item,int qty){
  int t=item.value("tier",0);
  string prefix=vi(str(item,"name"));
  if(t)prefix=string(str(item,"kind")=="weapon"?"V":"G")+to_string(t);
  else if(auto space=prefix.find(' ');space!=string::npos)prefix.resize(space);
  return prefix+(qty>1?" x"+to_string(qty):"");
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
 void hud(){
  auto& h=state["h"];int lvl=num(h,"lvl");
  panel(16,16,328,118);actor(58,99,0,0,1,4,role,media.armor);
  txt(str(h,"name")+"   Cấp "+to_string(lvl),92,32,20,gold);
  bar(93,61,225,num(h,"hp"),90+10*lvl,0xec585b);
  bar(93,77,225,num(h,"mp"),60,0x5da6ff);
  bar(93,93,225,stamina,100,mint);bar(93,109,225,num(h,"xp"),100*lvl,gold);
  panel(1090,16,174,146);mini(1097,24,10);center(vi(str(state["regions"][zone()],"name")),1177,130,14);
  panel(1110,172,154,42);center(to_string(num(h,"gold"))+" vàng",1187,183,20,gold);
  auto& tale=map()["story"];
  int chapter=state["story"].value("chapter",0),stage=state["story"].value("stage",0);
  string guide=str(tale,"name");
  string bossName=zone()?str(state["types"][world["spawns"][num(tale,"boss")][2].get<int>()],"name"):"";
  string objective=chapter>=6?"Đã hoàn thành cốt truyện":chapter!=zone()?"Đến "+vi(str(state["regions"][chapter],"name")):
    stage==1?(zone()?"Hạ "+bossName+"  (đông nam)":string("Đánh bù nhìn phía nam cổng")):(stage==2?"Về gặp ":"Gặp ")+guide;
  panel(16,146,335,42);txt(objective,27,158,17,mint);
  int row=1;
  for(auto& p:state["progress"])if(row<5&&!num(p,"claimed")){
   auto t=findRow("quests","id",num(p,"quest"));
   string s=vi(str(t,"name"))+"  "+to_string(num(p,"kills"))+"/"+to_string(num(t,"goal"));
   panel(16,146+row*40,307,38);txt(s,30,156+row*40,17);row++;
  }

  panel(179,647,922,56);
  center("J Đánh   K Chiêu   3/4 Uống   E Nói   F Nhặt   I Túi   B Kho   Q Nhiệm vụ   C Nhân vật   T Kỹ năng   M Bản đồ",640,666,16);
  if(menu.empty()&&!offline)return;
  DrawRectangle(0,0,1280,720,Fade(BLACK,.54));
  panel(254,88,772,544);
  center(offline?"Mất kết nối":vi(menu),640,112,30,gold);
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
  if(button("X",950,110,46)){menu="";return;}
  if(menu=="Pause"){
   center("WASD di chuyển   Shift chạy   Phím cách lướt   Giữ J hoặc K để đánh",640,202);
   if(button("Chơi tiếp",455,266,370))menu="";
   if(button("Lưu và đổi nhân vật",455,332,370))action("leave");
   if(button("Lưu và thoát",455,398,370)){closing=true;action("exit");}
   if(button(media.music?"Nhạc đang bật":"Nhạc đang tắt",448,473,154))media.music=!media.music;
   if(button("-",624,473,48))media.volume=std::max(0.f,media.volume-.1f);
   center(to_string(int(media.volume*100))+"%",726,483);
   if(button("+",774,473,48))media.volume=std::min(1.f,media.volume+.1f);
   if(media.audio)SetMasterVolume(media.volume);
   center("F11   Bật hoặc tắt toàn màn hình",640,547,18,mint);
  }else if(menu=="Map"){
   mini(373,193,3);center(zone()?"Trắng: Bạn   Xanh lá: Hướng dẫn   Hồng: Trùm   Xanh lam: Cổng   Đỏ: Quái":"Trắng: Bạn   Xanh lá: Mira   Cam: Sân tập   Xanh lam: Cổng",640,550,19);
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
    txt(vi(s[0]),300,a+9,22,gold);txt(vi(s[2]),476,a+10,18);
    if(button(status,782,a,193,40,status=="Đã học")&&status=="Mở khóa")action("learn",i);
   }
  }else if(menu=="Hero"){
   int atk=num(state["stats"],"attack"),def=num(state["stats"],"defense");
   media.draw(role,Idle,GetTime(),640,278,1,2);
   center(vi(str(h,"role_name"))+"    "+vi(world["classes"][role][6]),640,306,22,mint);
   center("Máu "+to_string(num(h,"hp"))+" / "+to_string(90+lvl*10)+"      Năng lượng "+to_string(num(h,"mp"))+" / 60      Kinh nghiệm "+to_string(num(h,"xp"))+" / "+to_string(100*lvl),640,356);
   center("Tấn công "+to_string(atk)+"      Phòng thủ "+to_string(def)+"      Chí mạng "+to_string(num(state["stats"],"crit"))+"%",640,404);
   center(bodyArmor.empty()?"Chưa mặc giáp":vi(str(bodyArmor,"name"))+"   +"+to_string(num(bodyArmor,"bonus"))+" thủ",640,440,19,tierColor(bodyArmor.value("tier",0)));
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
   actor(640,270,1,0,1,6);center("Rừng ở phía đông. Hãy mang hổ phách về trao đổi.",640,304);
   int a=350;
   for(string s:{"Quests","Shop","Sell","Heal"}){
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
   if(button("Bán vật phẩm",460,530,360))menu="Sell";
   if(button("Sau",846,530,130)&&n>5*(page+1))page++;
   center(to_string(num(h,"gold"))+" vàng",640,586,18,gold);
  }else if(menu=="Vault"){
   if(button("Túi đồ (I)",296,109,146)){menu="Bag";moveFrom=-1;return;}
   center(to_string(state["vault"].size())+" / 40 ô     V = Vũ khí    G = Giáp    Số = Cấp",640,171,18,mint);
   for(int i=0;i<40;i++){
    auto v=findRow("vault","slot",48+i);
    int a=291+i%8*88,b=216+i/8*48;
    auto item=v.empty()?J::object():findRow("items","id",num(v,"item"));
    if(button(v.empty()?"-":itemLabel(item,num(v,"qty")),a,b,82,39,vaultSlot==48+i))vaultSlot=48+i;
    if(item.value("tier",0))box(a+3,b+35,76,3,tierColor(num(item,"tier")));
   }
   auto v=findRow("vault","slot",vaultSlot);
   if(!v.empty()){
    auto item=findRow("items","id",num(v,"item"));
    describe(item,num(v,"qty"),484);
    if(button("Lấy cả chồng",465,545,350))action("withdraw",0,vaultSlot);
   }else center("Mở túi (I), chọn vật phẩm rồi nhấn Gửi kho.",640,510,20,gold);
  }else if(menu=="Bag"||menu=="Sell"){
   if(menu=="Bag"&&button("Kho đồ (B)",760,109,165)){moveFrom=-1;menu="Vault";return;}
   if(button("Sắp xếp",290,109,112))action("sort");
   for(int i=0;i<48;i++){
    auto s=findRow("bag","slot",i);
    int a=291+i%8*88,b=162+i/8*48;
    if(i>=40){a=290+(i-40)%4*176;b=404+(i-40)/4*48;}
    auto item=s.empty()?J::object():findRow("items","id",num(s,"item"));
    string name=s.empty()?"-":itemLabel(item,num(s,"qty"));
    string label=i>=40?vi(world["slots"][i-40])+" "+name:name;
    if(button(label,a,b,i>=40?170:82,39,slot==i)){
     if(moveFrom>=0&&i<40&&i!=moveFrom)action(IsKeyDown(KEY_LEFT_SHIFT)?"split":"move",0,moveFrom,i);
     moveFrom=-1;slot=i;
    }
    if(item.value("tier",0))box(a+3,b+35,i>=40?164:76,3,tierColor(num(item,"tier")));
   }
   auto s=findRow("bag","slot",slot);
   if(s.empty())center("V = Vũ khí    G = Giáp    Số = Cấp",640,515,18,mint);
   if(!s.empty()){
    auto i=findRow("items","id",num(s,"item"));
    if(moveFrom<0)describe(i,num(s,"qty"),515);else center("Chọn ô đích. Giữ Shift để tách một món.",640,515,19,gold);
    if(menu=="Sell"){if(slot<40&&button("Bán một món   "+to_string(num(i,"price")/2)+" vàng",470,550,340))action("sell",0,slot);}
    else{
     if(button(slot<40?"Dùng / Trang bị":"Tháo",290,550,222))action(slot<40?"use":"unequip",0,slot);
     if(slot<40&&button("Chuyển",527,550,218))moveFrom=slot;
     if(slot<40&&button("Gửi kho",755,550,105))action("deposit",0,slot);
     if(slot<40&&button("Vứt bỏ",867,550,120))action("discard",0,slot);
    }
   }
  }
 }
 void frame(){
  poll();blocked=busy();media.update(screen=="game"?zone():0);
  if(screen=="game"){
   if(closing&&!busy()){if(num(state["h"],"dead"))quit=true;else action("exit");}
   update(std::min(GetFrameTime(),.033f));scene();hud();
  }else{
   if(media.armor){EndTextureMode();media.bake(0);BeginTextureMode(canvas);}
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
 game.media.init();game.canvas=LoadRenderTexture(1280,720);game.terrain=LoadRenderTexture(3200,1920);
 game.world=J::parse(
 #include "world.inc"
 );
 emscripten_set_main_loop_arg(browserFrame,&game,0,true);
}
#else
int main(int argc,char** argv){
 bool smoke=argc>1&&string(argv[1])=="--smoke";
 curl_global_init(CURL_GLOBAL_DEFAULT);
 SetConfigFlags(FLAG_WINDOW_RESIZABLE);
 InitWindow(1280,720,"PixelQuest | Con đường Hổ Phách");SetExitKey(KEY_NULL);initVietnamese();SetTargetFPS(60);
 auto canvas=LoadRenderTexture(1280,720);
 {
 Game game;game.media.init();game.canvas=canvas;game.terrain=LoadRenderTexture(3200,1920);
 std::ifstream file(std::filesystem::u8path(string(GetApplicationDirectory())+"world.json"));
 if(!(file>>game.world))return 2;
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
   else if(frames==15){game.x=880;game.y=480;game.queuedInteract=true;}
   else if(frames==18&&num(game.state["story"],"stage")==0){
    if(game.menu!="Story")return 5;
    game.action("storyStart",0);
   }
   else if(frames==22){
    if(num(game.state["story"],"stage")!=1)return 6;
    game.x=1290;game.y=816;
   }
   else if(frames==24&&num(game.state["story"],"stage")==1)game.action("hit",num(game.map()["story"],"dummy"));
   else if(frames==30)game.menu="Bag";
   else if(frames==40)game.menu="Vault";
   else if(frames==50)game.menu="Quests";
   else if(frames==70&&game.zone()==0){game.menu="";game.x=1472;game.y=480;game.action("portal");}
   else if(frames==71){if(game.zone()!=1)return 4;game.menu="Map";}
   else if(frames==109)game.menu="";
  }
  if(smoke&&!game.busy()&&((integration&&frames==8)||frames==12||frames==28||frames==110)){
   Image capture=LoadImageFromTexture(canvas.texture);ImageFlipVertical(&capture);
   ExportImage(capture,frames==8?".deps/armor.png":frames==28?".deps/training-yard.png":frames==110?"forest.png":"preview.png");UnloadImage(capture);
  }
  if(smoke&&frames==115)started=GetTime();
  if(smoke&&(frames>=115||!game.busy())&&++frames==295){std::cout<<"FPS "<<180/(GetTime()-started)<<std::endl;break;}
 }
 game.media.close();UnloadRenderTexture(game.terrain);
 }
 UnloadRenderTexture(canvas);UnloadFont(uiFont);CloseWindow();curl_global_cleanup();
}
#endif
