 void stall(J& pos,bool buy){
  int a=pos[0],b=pos[1],trim=buy?0x54bdf2:0xf183a6;
  int cloth=buy?0x2269a0:0xac395d;
  DrawEllipse(a,b+8,71,13,Fade(BLACK,.24f));
  for(int side:{-1,1}){
   box(a+side*56-5,b-72,10,84,0x563522);
   box(a+side*56-3,b-66,4,76,0xc88550);
  }
  box(a-71,b-82,142,29,ink);
  for(int j=0;j<9;j++){
   int u=a-68+j*15,c=j%2?cream:trim;
   box(u,b-79,15,20,c);box(u,b-59,15,7,j%2?0xd3ab74:cloth);
   box(u+3,b-52,9,3,j%2?0xd3ab74:cloth);
  }
  actor(a,b,0,0,1,3,buy?1:3,trim,0);
  box(a-62,b-12,124,29,0x593326);box(a-59,b-9,118,22,0x985835);
  box(a-64,b-14,128,7,0xe4a46b);box(a-26,b-7,52,22,cloth);
  DrawPoly({float(a),float(b+4)},4,8,0,col(gold));
  for(int j=0;j<3;j++){
   int u=a-48+j*12;
   if(buy){box(u+2,b-30,4,7,cream);box(u,b-25,9,10,j==1?0x70ccff:0xff6569);}
   else for(int k=0;k<=j;k++){box(u,b-18-k*4,10,4,0xb0732d);box(u,b-18-k*4,9,2,gold);}
  }
  panel(a-85,b-126,170,39);
  center(buy?"E   An - Mua đồ":"E   Bình - Bán đồ",a,b-117,19,trim);
 }
 // The 2x2 original sector IDs stay stable. The final column owns IDs 4 and 5.
 int chamber(){return !zone()?0:x>=3200?4+(y>=960):(x>=1600)+2*(y>=960);}
 int colOf(int n){return n>=4?2:n%2;}
 int rowOf(int n){return n>=4?n-4:n/2;}
 int roomX(){return 1600*colOf(chamber());}
 int roomY(){return 960*rowOf(chamber());}
 bool unlocked(int n){return state["journey"]["open"][n].get<bool>();}
 string roomName(int n){return world["rooms"][zone()][n].get<string>();}
 int levelFor(int n){return zone()?map()["levels"][n].get<int>():1;}
 bool won(){return state["journey"]["won"].get<bool>();}
 int cores(){return num(state["journey"],"cores");}
 int cameraX=0,cameraY=0;
 void trail(int a,int b,string caption,bool open,int recommended){
  int c=open?(num(state["h"],"lvl")<recommended?0xff9653:mint):0xffb071;
  int side=zone()?a%1600<115?-1:a%1600>1485?1:0:1;
  int up=side?0:b%960<110?-1:1;
  int rim=zone()>1?0x564769:0x724436;
  int light=zone()>1?0x968593:0xc58550;
  int u=a+side*13,v=b+up*21;
  // A short lane runs into a cut in the cliff or hedge, at the perimeter.
  for(int j=-5;j<=7;j++){
   int px=u+side*j*10,py=v+up*j*10;
   box(px-(side?5:61),py-(side?61:5),side?10:122,side?122:10,0x332733);
   box(px-(side?4:59),py-(side?59:4),side?8:118,side?118:8,j%2?rim:light);
  }
  if(zone()<=1&&open){
   tile(u-54,v-74,108,106,0x112e35);
   for(int k=0;k<11;k++){
    int r=15+k*4;
    box(u-r,v-69+k*9,r*2,9,0x354b41+k*0x0d0803);
    box(u-r+3,v-69+k*9,r*2-6,2,0x465948+k*0x0c0902);
   }
   for(int j=0;j<12;j++)box(u-46+j*8,v-75,8,6+(j*17)%17,j%2?0x376539:0x467846);
  }
  if(zone()>1){
   tile(u-53,v-76,106,106,0x171325);
   for(int i=0;i<6;i++){
    int r=43-i*4;
    box(u-r,v+19-i*10,r*2,8,0x9f8a92-i*0x0e0c0c);
   }
  }
  for(int sign:{-1,1}){
   int px=u+sign*59,py=v+18;
   box(px-12,py-98,24,104,0x302333);
   for(int k=0;k<5;k++)box(px-9,py-96+k*20,18,18,k%2?rim:light);
   box(px-15,py-98,30,8,light);
   tile(px-9,py-70,18,24,ink);box(px-6,py-66,12,16,open?gold:0xce5650);
   DrawCircleGradient(px,py-56,32+4*sin(GetTime()*4),Fade(col(c),.46f),BLANK);
  }
  box(u-72,v-88,144,19,0x342134);box(u-68,v-85,136,12,rim);
  box(u-70,v-88,140,4,light);glyph(open?Star:Lock,u,v-79,c,2);
  if(!open)for(int j=-3;j<=3;j++){box(u+j*13-4,v-68,8,92,0x352334);box(u+j*13-3,v-68,3,91,0xc38966);}
  if(open)for(int k=0;k<3;k++){
   int dist=int(fmod(GetTime()*25,15))+k*14;
   int xx=a+side*(dist-50),yy=b+up*(dist-50);
   for(int i=-5;i<=5;i++)box(xx+up*i-abs(i)*side,yy+side*i-abs(i)*up,3,3,c);
  }
  bool inReach=hypotf(x-a,y-b)<86;
  // Don't pin an offscreen exit over the boss health bar or a neighboring sign.
  if(!inReach&&(a<cameraX-50||a>cameraX+1330||b<cameraY-20||b>cameraY+810))return;
  string label=string(inReach?"E   ":"")+caption;
  if(recommended>0)label+="   Cấp "+to_string(recommended);
  int w=widthOf(label,17)+30;
  int tx=std::clamp(a,cameraX+w/2+10,cameraX+1270-w/2);
  int ty=std::clamp(b+(up<0?58:-135),cameraY+111,cameraY+596);
  if(ty<cameraY+215&&(tx<cameraX+350||tx>cameraX+1000))ty=cameraY+218;
  if(chamber()==5&&up<0){
   if(tx>cameraX+1000)ty=cameraY+260;
   else if(tx+w/2>cameraX+410&&tx-w/2<cameraX+870)ty=cameraY+220;
  }
  panel(tx-w/2,ty,w,36);center(label,tx,ty+8,17,c);
 }
 void entrances(){
  int here=chamber();
  if(here==0){
   auto& g=map()["gate"];trail(g[0],g[1],zone()?"Đường về":"Rừng Xanh",true,zone()?0:1);
  }
  if(!zone())return;
  if(here==5&&map().contains("next")){
   auto& dest=map()["next"];
   trail(dest[0],dest[1],won()?vi(str(state["regions"][zone()+1],"name")):"Hạ trùm để đi tiếp",won(),world["maps"][zone()+1]["levels"][0]);
  }
  for(int i=0;i<int(world["links"].size());i++){
   auto& l=world["links"][i];
   if((l[0]!=here&&l[1]!=here)||(i==7&&!won()))continue;
   int k=l[0]==here?2:4,to=l[k==2?1:0];
   string name=i==7?"Đường tắt":(to==3||to==4?"Di tích · ":"")+roomName(to);
   bool open=unlocked(to)&&(k==4||won()||state["journey"]["complete"][here].get<bool>());
   trail(l[k],l[k+1],open?name:"Dọn ải để mở",open,levelFor(to));
  }
 }
 void roomDetails(int z){
  if(!z)return;
  // Layered paths, crystal seams, cells and hanging banners.

  {
   int room=chamber(),a=roomX(),b=roomY();
   DrawRectangle(a,b,1600,960,Fade(col(room==1?0x3f65a1:room==2?0xcc7132:0x23163d),room==0?0.f:room==3?.23f:.13f));
   if(z==1){
    for(int j=0;j<30;j++){
     int x=a+18+int(13*sin(j*.4+room));
     box(x,b+j*32,46,32,0x25666b);box(x+5,b+j*32+9,20,3,0x6bb7a7);
    }
   }
  }
  for(auto& p:map()["blocks"]){
   int a=p[0],b=p[1],w=p[2],h=p[3];
   if(w>=3000||h>=1900||a<roomX()||a>=roomX()+1600||b<roomY()||b>=roomY()+960)continue;
   int u=a+w/2,v=b+h-15;
   if(z==2)u+=int(scatter(a,b)%43)-21;
   if(z==1){
    for(int j=0;j<3;j++){box(u+j*11,v-6,4,12,cream);box(u+j*11-4,v-10,12,6,j%2?gold:0xff625b);}
   }else if(z==2){
    for(int j=-1;j<=1;j++){
     int top=v-52+18*abs(j),xx=u+j*18;
     box(xx-8,top,16,v-top,0x238daa);box(xx-6,top,6,v-top,0x87eff4);
     DrawPoly({float(xx),float(top)},4,11,0,col(0xc0ffff));
    }
   }else masonry(a,b,w,h,z);
  }
 }
 void orb(int a,int b,int i){
  int palette[]={0xff697a,0x6eaaff,0x7ce1a0,0xfbd46b};
  int c=palette[i];
  if(i==0){box(a-6,b-4,5,6,c);box(a+1,b-4,5,6,c);for(int j=0;j<5;j++)box(a-5+j,b+j-1,11-2*j,2,c);}
  if(i==1){DrawPoly({float(a),float(b)},4,7,0,col(c));box(a-2,b-3,2,4,cream);}
  if(i==2)for(int j=0;j<6;j++)box(a+(j<3?1:-2)-(j%3),b-6+j*2,5,2,c);
  if(i==3){DrawPoly({float(a),float(b)},4,7,0,col(c));DrawPoly({float(a),float(b)},4,3,0,col(ink));}
 }
 void meters(J& h,int lvl){
  int current[]={num(h,"hp"),num(h,"mp"),int(stamina),num(h,"xp")};
  int limit[]={num(state["stats"],"maxHp"),60,100,100*lvl};
  int hues[]={0xe65064,0x508cee,0x5acb92,0xeeb24a};
  for(int i=0;i<4;i++){
   int a=58+i*17;
   orb(100,a,i);bar(113,a-5,144,current[i],limit[i],hues[i]);
   center(to_string(current[i])+"/"+to_string(limit[i]),294,a-8,14);
  }
  int room=chamber();
  if(zone()){
   auto& run=state["journey"]["arena"];
   double remaining=respawnLeft();
   string goal;
   if(rewardDue())goal="E   Nhận quà di tích";
   else if(remaining>=0){
    goal=string(room==5?"Trùm":"Quái")+" hồi sinh sau "+to_string(int(std::ceil(remaining)))+"s   ·   F Thu đồ   ·   Y Đánh lại";
   }else if(finishedRoom())goal="F   Thu đồ    /    Y   Đánh lại    /    R   Về đầu vùng";
   else if(room==5)goal="Đấu trùm   /   Né vùng màu đỏ";
   else goal="Đợt "+to_string(num(run,"wave"))+"/"+to_string(num(run,"waves"))+"    ·    Còn "+to_string(run["active"].size())+" địch    ·    "+
    (state["journey"]["complete"][room].get<bool>()?"Lối đi đã mở":run.value("special",false)?"Ải di tích":"Dọn ải để mở cửa");
   panel(421,47,438,61);
   center(roomName(room)+"    /    Gợi ý cấp "+to_string(levelFor(room)),640,55,19,lvl<levelFor(room)?0xff9965:gold);
   int hue=remaining>=0&&remaining<=3?0xff9965:mint;
   center(goal,640,81,16,remaining>=0?hue:cream);
   if(remaining>=0){
    double duration=num(world["timing"],room==5?"bossRespawn":"roomRespawn")*.001;
    box(428,103,int(424*std::min(1.,remaining/duration)),3,hue);
   }
  }
  skillStrip(lvl);
  const char* targets[]={"Lõi nâng cấp","Thẻ kỹ năng","Bag","Vault","Talents","Hero","Map","Quests","Pause"};
  const char* keys[]={"L","V","I","B","T","C","M","Q","Esc"};
  const char* labels[]={"Lõi","Thẻ","Túi đồ","Kho","Kỹ năng","Hồ sơ","Bản đồ","Nhiệm vụ","Hệ thống"};
  int symbols[]={Gem,Stack,Pack,Lock,Bolt,Person,Chart,Book,SoundMark};
  for(int i=0;i<9;i++){
   int a=604+i*74,b=645,count=i==0?cores():i==1?draws():0;
   bool over=!offline&&menu.empty()&&hover(a,b,66,58);
   if(over)b-=4;
   tile(a,b,66,58,over?cream:count?gold:0x646486);
   tile(a+2,b+2,62,54,over?0x513458:0x23233e);
   glyph(symbols[i],a+33,b+19,count||over?gold:0xc0c5f2);
   center(keys[i],a+33,b+34,16,cream);
   if(count){
    int v=b+4+int(2*sin(GetTime()*4));
    DrawCircle(a+58,v,11,col(gold));center(to_string(count),a+58,v-9,16,ink);
   }
   if(over){
    int u=std::min(a+33,1193);
    tile(u-70,b-44,140,36,0x141427);center(labels[i],u,b-35,17,cream);
    if(IsMouseButtonPressed(0)){menu=targets[i];page=0;}
   }
  }
 }
 void coreMenu(){
  center("Lõi còn lại   "+to_string(cores())+"   /   Tối đa 6 lõi mỗi nhân vật",640,190,21,gold);
  center("Mỗi 2 cấp và lần đầu hạ từng trùm đều cho 1 lõi.",640,231,19);
  center("Nhận thêm 1 lõi khi lần đầu dọn cả hai nhánh trong một vùng.",640,262,18);
  const char* options[]={"Hồng ngọc   +2 công","Lam ngọc   +1 thủ","Ngọc gió   +6 tốc độ"};
  for(int i=0;i<3;i++){
   int n=state["journey"]["perks"][i];
   if(button(string(options[i])+"      "+to_string(n)+"/3",410,310+i*68,460,50,n==3)&&cores()&&n<3)action("core",i);
  }
  center("Chọn để gắn vĩnh viễn. Mỗi loại tối đa 3 lần.",640,519,17,mint);
  string list;
  for(int z=1;z<=5;z++)if(state["h"]["shrines"].value(to_string(z),0)==2)list+=(list.empty()?"":"  ·  ")+str(world["relics"][z],"name");
  center(list.empty()?"Lõi di tích chỉ có trong ải đặc biệt.":"Di tích   /   "+list,640,565,16,gold);
 }
