 int focusCard=0;
 int draws(){return state["journey"].value("draws",0);}
 string lastMenu;
 double openedAt=0;
 void cardMenu(){
  auto& trip=state["journey"];
  auto& hand=trip["offer"];
  auto& deck=trip["deck"];
  int n=deck.size();
  int symbols[]={Eye,Gem,Bolt,Heart,Blade,Shield,Flame,Feather};
  if(!trip.contains("draws")){center("Hãy cập nhật máy chủ để mở thẻ.",640,335);return;}
  auto& cards=world["cards"];
  if(key(KEY_LEFT))focusCard=(focusCard+2)%3;
  if(key(KEY_RIGHT))focusCard=(focusCard+1)%3;
  int inspecting=-1;
  for(int i=0;i<4;i++){
   int u=304+170*i;
   tile(u,531,162,46,0x514c6e);tile(u+2,533,158,42,0x20213a);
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
   if(!busy()&&(button("Gắn vĩnh viễn   /   "+str(cards[id],"name"),450,468,380,44,true,Stack)||key(KEY_ENTER))){
    action("card",id);focusCard=0;
   }
  }else{
   glyph(n==4?Stack:Lock,640,263,gold,6);
   center(n==4?"Bộ thẻ đã hoàn chỉnh":"Chưa có lượt chọn mới",640,323,26,gold);
   center("Lên cấp 2 hoặc lần đầu hạ một trùm để nhận 1 lượt.",640,376,19);
   center("Mỗi nhân vật được gắn tối đa 4 thẻ khác nhau.",640,410,19);
   center("Di chuột lên thẻ đã gắn để xem hiệu ứng.",640,469,17,mint);
  }
  string hint="Dùng chuột hoặc phím trái, phải để chọn. Nhấn Enter để gắn.";
  if(inspecting>=0){
   hint="";for(auto& l:cards[inspecting]["lines"])hint+=l.get<string>()+" ";
  }else if(!draws())hint="Các hiệu ứng tự kích hoạt khi đủ điều kiện.";
  center(hint,640,589,17,inspecting>=0?gold:0xb9b1d6);
 }
