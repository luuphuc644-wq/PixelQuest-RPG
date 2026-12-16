 int spellId=0,hoveredSpell=-1,queuedSpell=-1;
 double readyAt[3]{},hoverSince=0,queuedUntil=0;
 float windup=.17f;
 bool lockedDraft=false;
 double revealUntil=0;
 int revealedCard=-1;
 string resumeMenu;
 int spellHue(int id){
  static constexpr int hue[][3]={
   {0x6fffd0,0xccfd74,0xffca56},{0xffa05a,0x65cbff,0xffdb71},
   {0xcb94ff,0x77e2ff,0xfc83dc},{0xd293ff,0x62f6f1,0xff608c}};
  return hue[role][id];
 }
 // Distinct silhouettes make the skills recognizable even with cooldown shading.
 void rune(int id,int cx,int cy,int size,int hue){
  static const int marks[12][13]={
   {7,15,31,62,124,248,496,992,1984,896,2816,2048,4096},
   {16,49,99,198,397,795,1588,3308,3288,480,448,384,256},
   {0,4097,6147,7743,3966,2044,1016,496,248,124,56,16,0},
   {32,112,112,112,112,112,1022,2047,112,3315,6285,1032,2052},
   {0,504,1020,1822,3599,3191,3315,3801,1795,1006,504,48,0},
   {64,224,224,1252,1772,2044,2044,2044,504,496,224,224,64},
   {3,14,31,60,313,123,1010,2040,3696,3432,1992,1008,448},
   {64,1092,1638,884,504,240,4095,240,504,884,1638,1092,64},
   {64,224,224,1252,2044,1016,8188,1016,496,1000,1606,66,64},
   {4097,2051,1542,780,408,240,96,240,408,780,1542,2051,4097},
   {0,896,2016,3968,3840,7808,8032,3840,3968,2032,1016,496,0},
   {513,1543,3598,7196,6200,6256,6384,7616,3984,2032,1008,504,112}};
  int idx=role*3+id;
  for(int r=0;r<13;r++)for(int k=0;k<13;k++)if(marks[idx][r]&(1<<(12-k))){
   int a=cx+(k-6)*size,b=cy+(r-6)*size;
   box(a,b+size,size,size,0x170e31);
   box(a,b,size,size,r<4?cream:r<8?hue:ColorToInt(ColorBrightness(col(hue),-.2f))>>8);
  }
 }
 void skillStrip(int lvl){
  int focused=-1;
  panel(16,644,139,60);
  txt("J   Đánh",28,653,17,gold);txt("3 / 4   Dùng bình",28,677,14);
  for(int i=0;i<3;i++){
   auto& a=state["spells"][i];
   int l=163+i*89,c=spellHue(i),need=num(a,"level");
   bool open=lvl>=need,over=menu.empty()&&hover(l,636,83,71)&&!offline;
   float left=std::max(0.f,float(readyAt[i]-GetTime()));
   int t=over?637:644;
   if(over)focused=i;
   tile(l,t+3,83,60,0x100d1e);
   tile(l,t,83,60,over?cream:open?c:0x625c76);tile(l+2,t+2,79,56,0x201a37);
   DrawRectangleGradientV(l+4,t+4,75,51,Fade(col(c),open?.29f:.09f),BLANK);
   rune(i,l+27,t+24,2,open?c:0x716884);
   if(!open){
    DrawRectangle(l+3,t+4,76,51,Fade(col(ink),.53f));glyph(Lock,l+26,t+25,cream,2);
   }
   if(left>0)DrawRectangle(l+3,t+4,76,48,Fade(col(ink),.67f));
   string keyName(1,"KUO"[i]);
   center(keyName,l+62,t+8,19,open?cream:0xb3a0c2);
   if(!open)center("Cấp "+to_string(need),l+42,t+37,14,0xd9c7eb);
   else if(left>0)center(TextFormat("%.1f",left),l+31,t+15,20,cream);
   else center(to_string(num(a,"cost"))+" MP",l+42,t+37,14,num(state["h"],"mp")>=num(a,"cost")?0xa3deff:0xff8575);
   if(open)box(l+6,t+54,int(71*std::clamp(1.f-left*1000/num(a,"cooldown"),0.f,1.f)),3,c);
   if(over&&IsMouseButtonPressed(0)){queuedSpell=i;queuedUntil=GetTime()+.6;}
  }
  panel(431,644,102,60);
  float left=std::max(0.f,float(dashReady-GetTime()));
  glyph(Feather,451,665,left>0?0x9281aa:0x7bdaff);
  center(left>0?TextFormat("%.1f",left):"Lướt",493,655,16,mint);
  center("Space",482,678,15,cream);
  if(menu.empty()&&hover(431,644,102,60)&&IsMouseButtonPressed(0))queuedDash=GetTime()+.4;
  if(menu.empty()&&!offline){
   bool over=hover(540,644,56,60);tile(540,644,56,60,over?gold:0x6e6890);tile(542,646,52,56,0x232443);
   glyph(Book,568,664,gold,2);center("P",568,680,15);
   if(over&&IsMouseButtonPressed(0))menu="Chiêu thức";
   if(over)focused=3;
  }
  if(focused!=hoveredSpell){hoveredSpell=focused;hoverSince=GetTime();}
  if(focused<0||GetTime()-hoverSince<.38)return;
  if(focused==3){panel(453,593,230,40);center("P   Xem bộ chiêu thức",568,604,17);return;}
  auto& a=state["spells"][focused];int c=spellHue(focused),need=num(a,"level");
  int l=std::max(18,focused*89-35);
  panel(l,494,525,136);rune(focused,l+34,528,3,c);
  txt(str(a,"name"),l+68,514,22,c);
  txt(lvl>=need?"Đã mở":"Mở cấp "+to_string(need),l+393,518,17,lvl>=need?mint:gold);
  txt(str(a,"desc"),l+21,556,16,cream);
  txt(TextFormat("Tầm %d    /    %d MP    /    Hồi %.1f giây    /    Tối đa %d địch",num(a,"range"),num(a,"cost"),num(a,"cooldown")*.001,num(a,"limit")),l+21,591,16,0xb9c9ee);
 }
 void spellBook(){
  center(vi(str(state["h"],"role_name"))+"    /    Học tự động khi đủ cấp",640,161,18,mint);
  for(int i=0;i<3;i++){
   auto& a=state["spells"][i];int b=196+i*117,c=spellHue(i);
   tile(285,b,710,108,0x605875);tile(287,b+2,706,104,0x191931);
   DrawRectangleGradientH(290,b+5,290,98,Fade(col(c),.17f),BLANK);
   DrawPolyLinesEx({343.f,float(b+53)},4,43,0,2,col(c));
   rune(i,342,b+52,3,c);
   txt(string(1,"KUO"[i])+"    "+str(a,"name"),400,b+10,22,c);
   bool unlocked=num(state["h"],"lvl")>=num(a,"level");
   txt(unlocked?"Đã mở":"Cấp "+to_string(num(a,"level")),891,b+14,17,unlocked?mint:gold);
   txt(str(a,"desc"),400,b+42,17);
   txt(TextFormat("%d MP    /    %.1f giây    /    Tầm %d    /    Tối đa %d địch",num(a,"cost"),num(a,"cooldown")*.001,num(a,"range"),num(a,"limit")),400,b+72,16,0xb0c9f6);
  }
  if(button("T   Cây kỹ năng",460,559,360,43,false,Bolt))menu="Talents";
 }
