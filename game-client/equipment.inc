 int category=0;
 string weaponLabel(int code){
  const char* names[]={"Cung","Kiếm","Trượng","Song đao"};
  return names[code];
 }
 int emblemFor(const J& item){
  if(item.empty())return Plus;
  string k=str(item,"kind");
  if(k=="weapon"){
   int style=num(item.at("profile"),"type");
   return style==0?BowMark:style==2?StaffMark:style==3?TwinMark:Blade;
  }
  return k=="armor"||k=="offhand"||k=="legs"?Shield:k=="boots"?Boot:
         k=="head"?Person:k=="potion"?Heart:k=="mana"?Bolt:Gem;
 }
 J gearAt(int pos){
  auto row=findRow("bag","slot",pos);
  return stackedItem(row);
 }
 void bagPanel(){
  auto& stats=state["stats"];
  int lvl=num(state["h"],"lvl");
  if(button("Kho (B)",814,109,111)){menu="Vault";moveFrom=-1;return;}
  if(button("G  Lò rèn",418,109,117)){openForge(slot);return;}
  if(button("Sắp xếp",290,109,120))action("sort");
  const char* tabs[]={"Tất cả","Vũ khí","Giáp","Vật phẩm"};
  for(int i=0;i<4;i++)if(button(tabs[i],284+i*106,166,100,34,category==i)){
   category=i;moveFrom=-1;slot=-1;
  }
  int matches=0;
  for(int i=0;i<40;i++){
   auto s=findRow("bag","slot",i),item=gearAt(i);
   bool empty=item.empty();
   int tier=item.value("tier",0);
   string kind=item.value("kind","");
   int tab=kind=="weapon"?1:tier?2:3;
   if(category&&(empty||category!=tab))continue;
   int a=284+matches%8*53,b=213+matches/8*45;matches++;
   bool over=hover(a,b,48,40);
   int hue=tier?tierColor(tier):kind=="potion"?0xff7d8a:kind=="mana"?0x69befe:mint;
   tile(a,b,48,40,slot==i?gold:over?cream:tier?hue:0x514d70);
   tile(a+2,b+2,44,36,slot==i?0x754536:over?0x453f64:0x1b1c36);
   if(!empty){
    glyph(emblemFor(item),a+18,b+17,hue);
    if(s.value("rank",0))txt("+"+to_string(num(s,"rank")),a+30,b+3,13,gold);
    if(tier&&num(s,"qty")>1)txt("x"+to_string(num(s,"qty")),a+3,b+23,12,cream);
    center(tier?"C"+to_string(tier):"x"+to_string(num(s,"qty")),a+33,b+23,13,cream);
   }
   if(!blocked&&over&&IsMouseButtonPressed(0)){
    if(moveFrom>=0&&moveFrom!=i)action(IsKeyDown(KEY_LEFT_SHIFT)?"split":"move",0,moveFrom,i);
    slot=i;moveFrom=-1;
   }
  }
  if(!matches)center("Chưa có món nào trong nhóm này",493,306,18,0xb8aecb);
  panel(720,166,277,443);
  center("Đang trang bị",859,182,21,gold);
  DrawCircleGradient(857,271,72,Fade(col(spellHue(0)),.29f),BLANK);
  media.draw(role,Idle,GetTime(),859,322,1,1.35f);
  center(vi(str(state["h"],"role_name"))+"   /   Cấp "+to_string(lvl),859,331,18,mint);
  center("Công "+to_string(num(stats,"attack"))+"     Thủ "+to_string(num(stats,"defense")),859,357,17);
  for(int j=0;j<8;j++){
   int pos=40+j,a=735+(j%2)*127,b=389+(j/2)*45;
   auto item=gearAt(pos);
   int color=item.empty()?0x797394:tierColor(item.value("tier",0));
   bool over=hover(a,b,120,39);
   tile(a,b,120,39,slot==pos?gold:over?cream:color);
   tile(a+2,b+2,116,35,slot==pos?0x64402f:0x242241);
   glyph(item.empty()?Plus:emblemFor(item),a+16,b+19,color,1);
   string label=vi(world["slots"][j]);
   if(!item.empty())label+=" C"+to_string(item.value("tier",1));
   center(label,a+68,b+11,15,item.empty()?0xb7accf:cream);
   if(!blocked&&over&&IsMouseButtonPressed(0)){
    moveFrom=-1;slot=pos;
    if(item.empty())category=j==0?1:2;
   }
  }
  center("Chọn ô để thay hoặc tháo đồ",859,574,15,0xc8bddd);
  auto item=gearAt(slot);
  if(moveFrom>=0){
   center("Chọn ô đích. Giữ Shift để tách một món.",494,485,17,mint);
   if(button("Hủy chuyển",386,535,200))moveFrom=-1;
   return;
  }
  if(item.empty()){
   center(slot==40?"Chọn vũ khí trong túi":slot>40?"Chọn trang bị trong túi":"Chọn một món để xem chỉ số",494,467,19,mint);
   center("C là cấp trang bị. x là số lượng.",494,506,17,0xbdb3d0);
   return;
  }
  string kind=str(item,"kind");
  int tier=item.value("tier",0),dest=-1;
  for(int j=0;j<8;j++)if(world["slots"][j]==kind)dest=40+j;
  bool equipped=slot>=40;
  int delta=equipped?-num(item,"bonus"):num(item,"bonus")-gearAt(dest).value("bonus",0);
  string title=vi(str(item,"name"));
  if(tier)title+="    /    Cấp "+to_string(tier);
  center(title,494,433,17,tierColor(tier));
  if(dest>=0){
   bool atk=dest==40||dest>=46;
   int n=num(stats,atk?"attack":dest==44?"speed":"defense");
   string label=atk?"Công":dest==44?"Tốc độ":"Thủ";
   string details=label+" "+to_string(n)+"  ->  "+to_string(n+delta);
   if(kind=="weapon"){
    auto& prof=item["profile"];
    details+="    "+weaponLabel(num(prof,"type"))+"    Tầm "+to_string(num(prof,"range"))+"    "+to_string(num(prof,"delay"))+" ms";
   }
   center(details,494,454,16,delta>=0?mint:0xffb58b);
   center(item.value("trait",""),494,476,15,gold);
  }else center(kind=="material"?"Nguyên liệu":vi(kind)+"   +"+to_string(num(item,"bonus")),494,474,17,mint);
  if(!equipped&&!item.value("compatible",true))center("Chỉ dành cho "+vi(str(item["profile"],"role")),494,514,18,0xff9684);
  else if(!equipped&&tier>lvl)center("Cần đạt cấp "+to_string(tier),494,514,19,0xff9684);
  else if(dest>=0||kind=="potion"||kind=="mana"){
   string verb=equipped?"Tháo trang bị":kind=="armor"?"Mặc giáp":kind=="weapon"?"Cầm vũ khí":dest>=0?"Trang bị":"Sử dụng";
   if(button(verb,284,504,418,43,true,emblemFor(item)))action(equipped?"unequip":"use",0,slot);
  }
  if(!equipped){
   if(button("Chuyển",284,562,134,38)){moveFrom=slot;category=0;}
   if(button("Gửi kho",426,562,134,38))action("deposit",0,slot);
   if(button("Vứt bỏ",568,562,134,38))action("discard",0,slot);
  }
 }
