 Texture2D sunset{};
 bool reveal=false;
 double screenAt=0;
 void loadSunset(){
  string dir=GetApplicationDirectory();
#ifdef __EMSCRIPTEN__
  dir="";
#endif
  std::ifstream file(std::filesystem::u8path(dir+"sunset.png"),std::ios::binary);
  std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(file)),{});
  Image img=LoadImageFromMemory(".png",bytes.data(),int(bytes.size()));
  sunset=LoadTextureFromImage(img);UnloadImage(img);
  SetTextureFilter(sunset,TEXTURE_FILTER_BILINEAR);
 }
 void wordmark(){
  static const int letters[][7]={
   {30,17,17,30,16,16,16},{31,4,4,4,4,4,31},{17,17,10,4,10,17,17},
   {31,16,16,30,16,16,31},{16,16,16,16,16,16,31},{14,17,17,17,21,18,13},
   {17,17,17,17,17,17,14},{31,16,16,30,16,16,31},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4}
  };
  for(int pass=0;pass<3;pass++)for(int k=0;k<10;k++){
   int left=62+60*k+(k>=5?9:0);
   for(int i=0;i<7;i++)for(int j=0;j<5;j++)if(letters[k][i]&(16>>j)){
    int a=left+10*j,b=56+10*i;
    if(!pass)box(a-5,b-5,22,28,0x251834);
    else if(pass==1)box(a,b+5,12,12,k<5?0x9c6572:0xad4723);
    else{
     box(a,b,12,12,k<5?(i<4?0xfff9df:0xffdaa5):(i<4?0xffde69:0xffab3e));
     if(!i)box(a,b,12,3,0xffffff);
    }
   }
  }
  tile(208,153,310,36,0x342042);
  center("CON ĐƯỜNG HỔ PHÁCH",363,160,20,0xffdf9c);
  for(int a:{218,508})glyph(Star,a,171,gold,2);
  glyph(Star,660,56,cream,2+int(sin(GetTime()*3)>.4));
 }
 void backdrop(){
  float t=GetTime();
  DrawTexturePro(sunset,{0,0,float(sunset.width),float(sunset.height)},{0,0,1280,720},{0,0},0,WHITE);
  DrawRectangleGradientV(0,0,1280,232,Fade(col(0x1d1236),.5f),BLANK);
  DrawRectangleGradientV(0,590,1280,130,BLANK,Fade(col(0x130f26),.8f));
  DrawCircleGradient(293,574,94+sinf(t*8)*6,Fade(col(0xff9034),.36f),BLANK);
  for(int i=0;i<54;i++){
   bool fire=i<18;
   float p=fmodf(t*(fire?.41f:.09f)+i*.618f,1.f);
   int u=(fire?295+i*47%42-21:27+i*197%1210)+sin(i+t*1.3)*p*23;
   int v=(fire?580:685-i*19%160)-p*(fire?125:235);
   int w=i%3+2;DrawRectangle(u,v,w,w,Fade(col(i%2?gold:cream),sinf(p*PI)));
  }
  wordmark();
  if(button(media.music?"Nhạc bật":"Nhạc tắt",23,654,142,42,false,SoundMark))media.music=!media.music;
  int lead=screen=="create"?role:0;
  if(screen=="heroes"&&!heroes.empty()){
   int n=std::clamp((GetMouseY()-201)/96,0,int(heroes.size())-1);
   for(int i=0;i<4;i++)if(world["classes"][i][0]==heroes[n]["role_name"])lead=i;
  }
  media.draw(lead,Idle,t,398,616,-1,2.5f);
  if(screen!="create"){
   media.draw((lead+1)%4,Idle,t+.7,149,607,1,1.75f);
   media.draw((lead+2)%4,Idle,t+.33,574,605,-1,1.75f);
  }else{
   tile(255,635,320,46,0x21182e);
   center(vi(world["classes"][role][0])+"   /   "+vi(world["classes"][role][6]),415,648,19,cream);
  }
 }
 void accounts(){
  backdrop();
  bool reg=screen=="register",login=screen=="login",del=screen=="delete",list=screen=="heroes";
  int cx=975,left=cx-189;
  int top=(reg?53:login?112:86)+int(18*exp(-14*(GetTime()-screenAt)));
  int height=720-2*top;
  panel(cx-225,top,450,height);
  for(int sign:{-1,1}){
   box(cx+(sign==1?26:-171),top+1,145,2,0xffcf7c);
   glyph(Star,cx+sign*33,top,gold,1);
  }
  DrawPoly({float(cx),float(top)},4,28,0,col(0x261b36));
  DrawPolyLinesEx({float(cx),float(top)},4,27,0,3,col(gold));
  glyph(list?Pack:reg?Plus:del?Cross:login?Gem:Person,cx,top,0xffdf86,3);
  string label=reg?"Đăng ký":login?"Đăng nhập":del?"Xóa nhân vật":list?"Chọn nhân vật":"Tạo nhân vật";
  center(label,cx,top+40,32,0xffe9bf);
  if(list){
   center(heroes.empty()?"Hãy tạo nhân vật đầu tiên":"Chọn một nhân vật để tiếp tục",cx,top+81,17,0xc7bcd8);
   int n=0;
   for(auto& h:heroes){
    int a=top+119+n++*96;
    bool over=hover(left,a,318,80);
    tile(left,a,318,80,over?gold:0x615979);
    tile(left+2,a+2,314,76,over?0x453453:0x282741);
    int r=0;for(int i=0;i<4;i++)if(world["classes"][i][0]==h["role_name"])r=i;
    DrawCircle(left+39,a+41,30,col(0x17162c));media.draw(r,Idle,GetTime()+n,left+39,a+68,1,.73f);
    txt(str(h,"name"),left+80,a+13,21,cream);
    txt(vi(str(h,"role_name"))+"    Cấp "+to_string(num(h,"lvl")),left+80,a+44,17,mint);
    glyph(Play,left+292,a+40,over?gold:0xc2a5af);
    if(!busy()&&((key(KEY_ENTER)&&n==1)||(over&&IsMouseButtonPressed(0)))){
     heroPath="characters/"+to_string(num(h,"id"));request("load",heroPath);
    }
    if(button("Xóa",left+328,a+16,50,48)){selectedName=str(h,"name");heroPath="characters/"+to_string(num(h,"id"));go("delete");}
   }
   if(!n){
    for(int i=0;i<4;i++){
     int px=left+45+i*96;
     media.draw(i,Idle,GetTime()+i*.24,px,top+333,i<2?1:-1,.86f);
     center(vi(world["classes"][i][0]),px,top+350,16,mint);
    }
    center("Bốn lớp nhân vật đang chờ bạn",cx,top+224,19,cream);
   }
   if(n<3&&button("Tạo nhân vật",left,top+119+n*96,378,58,true,Plus))go("create");
   if(button("Đăng xuất",left,top+height-78,378,46,false,Door))request("logout","auth/logout",J::object());
   return;
  }
  int count=reg?4:login?2:1;
  string names[]={login?"Tên đăng nhập hoặc email":del?"Nhập tên nhân vật để xác nhận":reg?"Tên đăng nhập":"Tên nhân vật",reg?"Email":"Mật khẩu","Mật khẩu","Nhập lại mật khẩu"};
  if(!busy()){
   if(key(KEY_TAB))field=(field+1)%count;
   int ch;while((ch=GetCharPressed()))if(ch>=33&&ch<=126&&fields[field].size()<64)fields[field]+=char(ch);
   if((key(KEY_BACKSPACE)||IsKeyPressedRepeat(KEY_BACKSPACE))&&fields[field].size())fields[field].pop_back();
  }
  for(int i=0;i<count;i++){
   int a=top+(login?105:92)+i*(login?95:84);
   bool password=(login&&i==1)||(reg&&i>=2);
   bool active=i==field;
   int edge=active?gold:0x595579;
   txt(names[i],left,a,18,active?cream:0xd7cde8);
   if(!busy()&&hover(left,a+24,378,46)&&IsMouseButtonPressed(0)){
    field=i;
    if(password&&GetMouseX()>left+333)reveal=!reveal;
   }
   tile(left,a+26,378,46,edge);tile(left+2,a+28,374,42,0x15152a);
   glyph(password?Lock:i==1?Mail:Person,left+23,a+49,active?gold:0x9488b2);
   if(password)glyph(Eye,left+354,a+49,reveal?mint:0x9488b2);
   string s=password&&!reveal?string(fields[i].size(),'*'):fields[i];
   while(widthOf(s,20)>(password?280:320))s.erase(0,1);
   txt(s,left+48,a+38,20,0xfaf7ff);
   if(active&&int(GetTime()*2)%2)box(left+50+widthOf(s,20),a+38,2,21,gold);
  }
  if(count==1){
   if(del){
    center(selectedName,cx,top+231,29,gold);
    center("Bạn sẽ mất toàn bộ tiến trình",cx,top+288,20,0xff9495);
    center("của nhân vật này.",cx,top+316,20,0xff9495);
   }else{
    if(key(KEY_LEFT))role=(role+3)%4;
    if(key(KEY_RIGHT))role=(role+1)%4;
    center("Chọn lớp nhân vật",cx,top+187,18,0xd7cde8);
    for(int i=0;i<4;i++){
     int a=left+96*i;
     media.draw(i,Idle,GetTime()+i*.2,a+45,top+272,1,.72f);
     if(button(vi(world["classes"][i][0]),a,top+281,90,39,role==i))role=i;
    }
    center(vi(world["classes"][role][6]),cx,top+338,22,mint);
    center(world["traits"][role],cx,top+369,15);
   }
  }
  int submit=top+height-(login?180:140);
  if(button(label,left,submit,378,53,true,del?Cross:Play)||(!busy()&&key(KEY_ENTER))){
   if(reg)request("register","auth/register",{{"username",fields[0]},{"email",fields[1]},{"password",fields[2]},{"confirm",fields[3]}});
   else if(login)request("login","auth/login",{{"identifier",fields[0]},{"password",fields[1]}});
   else if(del)request("list",heroPath,{{"confirm",fields[0]}},"DELETE");
   else request("list","characters",{{"name",fields[0]},{"class",world["classes"][role][0]}});
  }
  if(login)center("Bạn chưa có tài khoản?",cx,submit+73,16,0xbfb5d3);
  if(button(login?"Đăng ký":"Quay lại",left,top+height-69,378,42,false,login?Plus:Back))go(login?"register":reg?"login":"heroes");
 }
