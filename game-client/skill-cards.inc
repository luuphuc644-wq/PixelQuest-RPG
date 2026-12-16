 int focusCard=0,swapSlot=-1,pendingCard=-1;
 int draws(){return state["journey"].value("draws",0);}
 string lastMenu;
 double openedAt=0;
 void cardMenu(){
  auto& trip=state["journey"];
  auto& hand=trip["offer"];
  auto& deck=trip["deck"];
  int n=deck.size();
  int symbols[]={Eye,Gem,Bolt,Heart,Blade,Shield,Flame,Feather,Eye,Feather,Shield,Blade,Gem,Star,Blade,Boot};
  if(!trip.contains("draws")){center("Hãy cập nhật máy chủ để mở thẻ.",640,335);return;}
  auto& cards=world["cards"];
  if(revealUntil>GetTime()){
   bool keep=revealedCard<0;
   int c=keep?mint:num(cards[revealedCard],"color");
   float f=1-float(revealUntil-GetTime())/.92f;
   float radius=66+sin(PI*f)*32;
   DrawCircleGradient(640,335,radius+80,Fade(col(c),.52f),BLANK);
   for(int j=0;j<18;j++){
    float a=j*PI/9+f*.84f,r=49+(j%3+2)*f*60;
    flare({640+r*cosf(a),335+.64f*r*sinf(a)},c,13*(1-f),1-f);
   }
   DrawPolyLinesEx({640,335},4,radius,90*f,3,col(c));
   DrawPolyLinesEx({640,335},4,radius-6,-90*f,2,col(cream));
   glyph(keep?Stack:symbols[revealedCard],640,335,c,7);
   center(keep?"ĐÃ GIỮ BỘ THẺ":"ĐÃ GẮN THẺ",640,196,20,cream);
   center(keep?"Sẵn sàng chiến đấu":str(cards[revealedCard],"name"),640,454,32,c);
   return;
  }
  if(key(KEY_LEFT))focusCard=(focusCard+2)%3;
  if(key(KEY_RIGHT))focusCard=(focusCard+1)%3;
  int inspecting=-1;
  for(int i=0;i<4;i++){
   int u=304+170*i;
   if(n==4&&draws()&&!busy()&&(key(KEY_ONE+i)||(hover(u,531,162,46)&&IsMouseButtonPressed(0))))swapSlot=i;
   bool picked=swapSlot==i&&draws();
   tile(u,531,162,46,picked?gold:0x514c6e);tile(u+2,533,158,42,picked?0x614033:0x20213a);
   if(i<n){
    int id=deck[i];auto& c=cards[id];
    glyph(symbols[id],u+22,554,num(c,"color"));txt(str(c,"name"),u+43,545,17);
    if(hover(u,531,162,46))inspecting=id;
   }else{
    glyph(Plus,u+37,554,0x747190);txt("Ô trống",u+59,545,17,0xaaa2be);
   }
  }
  if(draws()){
   center("Chọn 1 trong 3 thẻ     /     Còn "+to_string(draws())+" lượt     /     Đã gắn "+to_string(n)+"/4",640,161,18,mint);
   for(int i=0;i<3;i++){
    int id=hand[i];auto& c=cards[id];
    int a=301+i*230,hue=num(c,"color"),cx=a+109;
    bool over=hover(a,200,218,246);
    if(over&&(GetMouseDelta().x||GetMouseDelta().y||IsMouseButtonPressed(0)))focusCard=i;
    bool selected=i==focusCard;
    float t=GetTime()-openedAt;
    int b=205+int(9*expf(-14*std::max(0.f,t-.033f*i)))-(selected?8:0);
    tile(a,b+4,218,244,0x0e0c22);
    tile(a,b,218,244,selected?hue:0x665a7b);
    tile(a+3,b+3,212,238,0x1a172f);
    DrawRectangleGradientV(a+6,b+6,206,226,Fade(col(hue),selected?.32f:.18f),BLANK);
    int v=b+64+int(3*sin(GetTime()*2+i));
    DrawCircleGradient(cx,v,60,Fade(col(hue),.48f),BLANK);
    DrawPolyLinesEx({float(cx),float(v)},4,48,0,2,col(hue));
    DrawPoly({float(cx),float(v)},4,41,0,col(0x211f3e));
    glyph(symbols[id],cx,v,hue,5);
    for(int sign:{-1,1}){
     glyph(Star,cx+sign*62,v-12*sign,hue,1+int(sin(GetTime()*3+i*2+sign)>.45));
     box(cx+(sign==1?9:-76),b+155,67,1,hue);
    }
    glyph(Star,cx,b+155,hue,1);
    center(str(c,"name"),cx,b+117,24,hue);
    int line=b+167;
    for(auto& l:c["lines"]){center(l,cx,line,17,0xf1ecfa);line+=21;}
   }
   int id=hand[focusCard];
   bool full=n==4;
   string verb=!full?"Gắn thẻ   /   "+str(cards[id],"name"):swapSlot<0?"Chọn ô muốn thay ở dưới":"Thay ô "+to_string(swapSlot+1)+" bằng "+str(cards[id],"name");
   if(!busy()&&(button(verb,full?336:450,468,380,44,!full||swapSlot>=0,Stack)||key(KEY_ENTER))){
    if(!full||swapSlot>=0){pendingCard=id;action("card",id,swapSlot);focusCard=0;}
    else note("Nhấn phím 1 đến 4 hoặc chọn thẻ đang gắn để thay.");
   }
   if(full&&!busy()&&(button("H   Giữ bộ hiện tại",731,468,217,44)||key(KEY_H)))action("keepCards");
  }else{
   glyph(n==4?Stack:Lock,640,263,gold,6);
   center(n==4?"Bộ thẻ đã hoàn chỉnh":"Chưa có lượt chọn mới",640,323,26,gold);
   center("Mỗi lần lên cấp hoặc hạ trùm mới cho 1 lượt.",640,376,19);
   center("Tối đa 4 thẻ cùng lúc. Khi đủ ô, bạn có thể thay thẻ.",640,410,19);
   center("Di chuột lên thẻ đã gắn để xem hiệu ứng.",640,469,17,mint);
  }
  string hint="Dùng chuột hoặc phím trái, phải để chọn. Nhấn Enter để gắn.";
  if(n==4&&draws())hint="Trái, phải chọn thẻ mới. Phím 1 đến 4 chọn ô cần thay. Enter để gắn.";
  if(inspecting>=0){
   hint="";for(auto& l:cards[inspecting]["lines"])hint+=l.get<string>()+" ";
  }else if(!draws())hint="Các hiệu ứng tự kích hoạt khi đủ điều kiện.";
  center(hint,640,589,17,inspecting>=0?gold:0xb9b1d6);
 }
