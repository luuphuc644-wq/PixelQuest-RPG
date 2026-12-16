 // Bell fragments tell a continuous story, from the village to the final toll.
 int sceneKind=0,storyPage=0,shrineSide=0;
 double eventAt=-20;
 string heading,subtitle;
 bool finishedRoom(){return zone()&&state["journey"]["arena"].value("done",false);}
 bool rewardDue(){return zone()&&state["journey"]["arena"].value("prize",false);}
 double returnedAt=-20;
 double respawnLeft(){
  if(!finishedRoom()||rewardDue())return -1;
  double deadline=state["journey"]["arena"].value("respawnAt",0.0);
  return deadline>0?std::max(0.0,(deadline-serverTime())*.001):-1;
 }
 void returnEffect(float a,float b,bool elite){
  float phase=float(GetTime()-returnedAt);
  if(phase<0||phase>1)return;
  float radius=(elite?80:43)*(1-.42f*phase);
  Color tint=Fade(col(elite?gold:0x81ffde),1-phase);
  DrawEllipseLines(int(a),int(b),radius,radius*.36f,tint);
  for(int k=0;k<10;k++){
   float angle=PI*k/5+phase*2;
   DrawPoly({a+radius*cosf(angle),b+radius*.36f*sinf(angle)-phase*(48+8*(k%4))},4,4-2*phase,0,tint);
  }
 }
 void banner(string s,string detail){heading=s;subtitle=detail;eventAt=GetTime();}
 void chapterPanel(int mode){
  sceneKind=mode;storyPage=0;menu="Khúc chuông";
 }
 void storyMoment(){
  const char* places[]={"","Rừng Xanh","Hang Cổ","Ngục Lãng Quên","Lâu Đài Bóng Tối","Đền Rồng"};
  const char* scenes[]={"","Theo những dấu chân bạc, bạn nghe tiếng chuông trong rừng.",
   "Có người đang gọi tên bạn từ trong vách đá.",
   "Trên song sắt, ai đó đã khắc tên Nia hàng trăm lần.",
   "Tro vẫn rơi. Một ngọn lửa tím cháy trên ngai trống.",
   "Chỉ còn một nhịp chuông trước khi lửa tràn về làng."};
  const char* shrines[]={"","Đom đóm chỉ đường tới mảnh chuông đầu tiên.",
   "Dưới lớp băng, nhịp đập của đá vang lên.",
   "Một luồng gió mang lời nhắn của người tù cuối cùng.",
   "Từ đống tro tàn, một con mắt bằng vàng mở ra.",
   "Giữa biển nham thạch, một vì sao vẫn chưa tắt."};
  if(!zone())return;
  int n=chamber();
  if(n==0)banner(places[zone()],scenes[zone()]);
  else if(n==3||n==4)banner("Ải đặc biệt   /   "+roomName(n),shrines[zone()]);
  else if(n==5)banner(roomName(n),finishedRoom()?"Y để thách đấu lại trùm":"Tránh đòn đỏ. Đợi lời nhắc phản công.");
  else banner(roomName(n),n==1?"Dấu chuông dẫn về phía những cánh cửa phía đông.":"Từ dưới chân, bạn nghe thấy nhịp chuông đáp lại.");
 }
 void eventRibbon(){
  float f=GetTime()-eventAt;
  if(f<0||f>3.7f||!menu.empty())return;
  int dy=int(33*expf(-10*f)+std::max(0.f,f-3.45f)*200);
  int b=535+dy;
  if(counterWindow())return;
  int w=std::max({widthOf(heading,22),widthOf(subtitle,17),342})+80;
  int a=640-w/2;
  DrawRectangleGradientH(a-72,b,72,70,BLANK,Fade(col(0x130e2a),.92f));
  DrawRectangle(a,b,w,70,Fade(col(0x130e2a),.92f));
  DrawRectangleGradientH(a+w,b,72,70,Fade(col(0x130e2a),.92f),BLANK);
  box(a,b,w,2,0xbd8c53);box(a,b+68,w,2,0xbd8c53);
  for(int i:{-1,1})glyph(Star,640+i*w/2,b+33,gold);
  center(heading,640,b+9,22,gold);center(subtitle,640,b+39,17);
 }
 void bell(int x,int y,int s,int shade){
  DrawCircleGradient(x,y,27*s,Fade(col(shade),.36f),BLANK);
  auto r=[&](int a,int b,int w,int h,int c){box(x+a*s,y+b*s,w*s,h*s,c);};
  r(-3,-15,6,6,0x9a562f);r(-2,-14,4,3,gold);r(-1,-13,2,2,ink);
  for(int i=0;i<17;i++){
   int w=i<5?4+i:i>12?9+i-13:9;
   r(-w,-10+i,w*2,2,0x723648);
   r(-w+1,-10+i,w*2-2,1,shade);
   r(-w+2,-10+i,2,1,cream);r(w-4,-10+i,3,1,0xb15a36);
  }
  r(-13,6,26,4,0x572e36);r(-12,6,24,2,shade);r(-2,10,4,3,gold);
  glyph(Star,x,y-s,cream,s);
 }
 void chronicle(){
  bool end=sceneKind==2,win=sceneKind==1;
  const char* intro[]={"Đêm không tiếng chuông","Gửi người giữ lửa"};
  string title=end?"Hồi chuông trở về":win?"Khoảnh khắc tĩnh lặng":intro[storyPage];
  string first=end?"Mira kéo dây. Những mái nhà bên kia đồi lần lượt lên đèn.":
     win?"Dragon gục xuống. Giữa tro nóng, mảnh chuông cuối vẫn sáng.":
     storyPage?"Mira đặt vào tay bạn một mảnh hổ phách còn ấm.":"Đêm ấy, chuông làng rung lên lần thứ mười ba rồi vỡ tan.";
  string second=end?"Lần này, tất cả cùng nghe tiếng chuông. Không một ai bị lãng quên.":
     win?"Mang nó về cho Sol để nối lại lời hứa với dân làng.":
     storyPage?"Hãy gặp cô ấy ở sân tập phía nam. Từ đó, lần theo tiếng vọng.":"Sáng hôm sau, ngoài rìa rừng đã có những dấu chân bằng bạc.";
  int c=end?mint:win?0xff9871:gold;
  DrawRectangle(274,163,730,213,col(0x15112b));
  DrawRectangleGradientV(274,164,730,210,Fade(col(c),.12f),BLANK);
  for(int i=0;i<52;i++){
   int a=292+scatter(i,7)%695,b=175+int(fmod(51*i+GetTime()*(9+i%13),177));
   DrawRectangle(a,b,2+i%3,2+i%3,Fade(col(c),.24f+.19f*sinf(i+GetTime()*3)));
  }
  for(int i=0;i<3;i++){
   int radius=60+i*34+int(fmod(GetTime()*17,34.));
   DrawEllipseLines(640,300,radius,radius/2,Fade(col(c),.34f));
  }
  bell(640,267+int(sin(GetTime()*2)*5),5,c);
  center(title,640,393,27,c);center(first,640,439,19);center(second,640,472,18,0xbabddd);
  if(button(end?"Tiếp tục khám phá":win?"Tiếp tục":"Enter    "+string(storyPage?"Bắt đầu hành trình":"Tiếp theo"),470,535,340,52,true,Play)||key(KEY_ENTER)||key(KEY_E)){
   if(end||win||storyPage)menu="";
   else {storyPage++;media.play(4);}
  }
 }
 void shrinePanel(){
  auto item=findRow("items","id",num(state["journey"],"specialItem"));
  auto& relic=world["relics"][zone()];
  if(key(KEY_LEFT)||key(KEY_RIGHT))shrineSide=1-shrineSide;
  center("Chỉ nhận một lần trong vùng này. Chọn vũ khí hoặc lõi.",640,166,18,cream);
  for(int i=0;i<2;i++){
   int a=291+i*359,b=214,c=i?0x89ecff:0xffbc64;
   bool over=hover(a,b,339,257);
   if(over&&(IsMouseButtonPressed(0)||GetMouseDelta().x||GetMouseDelta().y))shrineSide=i;
   bool sel=shrineSide==i;
   if(sel)b-=6;
   tile(a,b,339,257,sel?c:0x514869);
   tile(a+3,b+3,333,251,0x201b38);
   DrawRectangleGradientV(a+5,b+5,329,240,Fade(col(c),.16f),BLANK);
   center(i?"LÕI DI TÍCH":"VŨ KHÍ CỦA LỚP",a+169,b+20,17,c);
   int cy=b+94+int(3*sinf(GetTime()*3));
   DrawCircleGradient(a+169,cy,68,Fade(col(c),.47f),BLANK);
   DrawPolyLinesEx({float(a+169),float(cy)},4,45,0,3,col(c));
   glyph(i?Gem:emblemFor(item),a+169,cy,c,5);
   center(i?str(relic,"name"):vi(str(item,"name")),a+169,b+150,19,c);
   center(i?"Gắn vĩnh viễn":"Cấp "+to_string(num(item,"tier"))+"    /    +"+to_string(num(item,"bonus"))+" công",a+169,b+185,17);
   center(i?str(relic,"desc"):str(item,"trait"),a+169,b+213,15,0xd2cff9);
  }
  if(button(shrineSide?"Gắn lõi di tích":"Nhận vũ khí",462,506,356,49,true,Star)||key(KEY_ENTER))action("shrine",shrineSide+1);
  center("Dùng phím trái, phải rồi Enter. Nhấn E để mở lại nếu đã đóng.",640,578,16,mint);
 }
