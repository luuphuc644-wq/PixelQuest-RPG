 // A recipe includes every matching stack in this hero's bag and vault, never worn gear.
 int forgePage=0,forgeFocus=0;
 double forgedAt=-10;
 string craftedLabel;
 J stackedItem(const J& row){
  if(row.empty())return J::object();
  J item=findRow("items","id",num(row,"item"));
  int rank=row.value("rank",0);
  item["rank"]=rank;
  if(rank){
   item["name"]=vi(str(item,"name"))+" +"+to_string(rank);
   item["bonus"]=num(item,"bonus")+rank*num(state["forge"],"step");
  }
  return item;
 }
 void openForge(int selected=-1){
  menu="Lò rèn";moveFrom=-1;forgePage=0;forgeFocus=selected;
 }
 void forgePanel(){
  struct Batch{int id,rank,count,slot;};
  std::vector<Batch> batches;
  for(string list:{"bag","vault"})for(auto& row:state[list]){
   int id=num(row,"item"),pos=num(row,"slot"),rank=row.value("rank",0);
   if(pos>=40&&pos<48)continue;
   auto item=findRow("items","id",id);
   if(item.value("kind","")!="weapon")continue;
   auto it=std::find_if(batches.begin(),batches.end(),[=](const Batch& a){return a.id==id&&a.rank==rank;});
   if(it!=batches.end())it->count+=num(row,"qty");
   else batches.push_back({id,rank,num(row,"qty"),pos});
  }
  int limit=num(state["forge"],"maxRank"),step=num(state["forge"],"step");
  std::stable_sort(batches.begin(),batches.end(),[=](const Batch& a,const Batch& b){
   return (a.count>=3&&a.rank<limit)>(b.count>=3&&b.rank<limit);
  });
  if(button("Túi đồ",291,110,119,39,false,Pack)){menu="Bag";return;}
  center("Gộp 3 món cùng tên và bậc từ túi hoặc kho. Giữ nguyên vũ khí đang đeo.",640,166,17,mint);
  if(batches.empty()){
   glyph(Blade,640,305,gold,6);
   center("Chưa có vũ khí dự trữ",640,369,27);
   center("Tháo vũ khí hoặc thu thập thêm trong các ải.",640,418,19,mint);
  }else{
   for(int i=0;i<int(batches.size());i++)if(batches[i].slot==forgeFocus)forgePage=i;
   forgeFocus=-1;
   int n=int(batches.size());
   if(button("<",297,214,54,46)||key(KEY_LEFT))forgePage=(forgePage+n-1)%n;
   if(button(">",930,214,54,46)||key(KEY_RIGHT))forgePage=(forgePage+1)%n;
   forgePage=std::clamp(forgePage,0,n-1);
   auto chosen=batches[forgePage];
   auto item=findRow("items","id",chosen.id);
   int c=tierColor(num(item,"tier")),symbol=emblemFor(item);
   string name=vi(str(item,"name"));
   center(name+"   +"+to_string(chosen.rank),640,209,25,c);
   center("Mẫu "+to_string(forgePage+1)+" / "+to_string(n)+"     ·     Có "+to_string(chosen.count)+" món",640,247,17);
   for(int i=0;i<3;i++){
    int a=345+i*113,b=332;
    bool full=i<chosen.count;
    if(i)glyph(Plus,a-57,b,gold,2);
    tile(a-41,b-41,82,82,full?c:0x615679);tile(a-38,b-38,76,76,0x1e1b34);
    glyph(symbol,a,b,full?c:0x615679,4);
   }
   for(int i=0;i<4;i++)glyph(Play,670+i*25,333,i==int(GetTime()*5)%4?cream:gold);
   DrawCircleGradient(849,331,86,Fade(col(gold),.42f),BLANK);
   DrawPoly({849,331},4,65,0,col(gold));DrawPoly({849,331},4,60,0,col(ink));
   glyph(symbol,849,331,c,5);
   int power=num(item,"bonus")+step*chosen.rank;
   bool capped=chosen.rank>=limit;
   center(capped?"Đã đạt bậc tối đa":"Công "+to_string(power)+"   >   "+to_string(power+step)+"     /     Bậc +"+to_string(chosen.rank+1),640,412,22,gold);
   center(str(item,"trait")+"   /   "+vi(str(item["profile"],"role")),640,451,17,mint);
   if(!capped&&chosen.count>=3){
    if(button("Ghép 3 vũ khí    /    Enter",455,500,370,50,true,HammerMark)||key(KEY_ENTER)){
     if(!busy()){craftedLabel=name+" +"+to_string(chosen.rank+1);action("forge",chosen.id,chosen.slot);}
    }
   }else if(!capped)center("Còn thiếu "+to_string(3-chosen.count)+" món cùng bậc",640,510,21,0xff9b79);
  }
  center("Kết quả ưu tiên vào túi. Khi túi đầy, kiểm tra kho B.",640,574,17,0xc4b9dc);
  float t=GetTime()-forgedAt;
  if(t<1.1f){
   panel(372,283,536,117);
   for(int i=0;i<16;i++){
    float angle=i*PI/8;
    flare({640+cosf(angle)*t*267,345+sinf(angle)*t*97},gold,11,1-t/1.1f);
   }
   center("RÈN THÀNH CÔNG",640,303,19,gold);center(craftedLabel,640,342,24);
  }
 }
