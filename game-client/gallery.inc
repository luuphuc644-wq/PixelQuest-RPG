// Offline art review. No authentication, game actions or saved characters.
void renderGallery(Game& g){
 auto capture=[&](string name){
  EndTextureMode();
  Image out=LoadImageFromTexture(g.canvas.texture);ImageFlipVertical(&out);
  if(!ExportImage(out,(".deps/"+name+".png").c_str()))throw std::runtime_error("Gallery export failed");
  UnloadImage(out);
 };
 BeginTextureMode(g.canvas);
 ClearBackground(col(0x151328));
 for(int i=0;i<4;i++){
  int a=161+320*i;
  int hue=std::array<int,4>{0x87ed56,0x59adff,0xc297ff,0x4af5dc}[i];
  DrawCircleGradient(a,158,160,Fade(col(hue),.32f),BLANK);
  g.media.draw(i,Idle,.2,a,268,1,2.5f);
  center(vi(g.world["classes"][i][0]),a,293,27,hue);
  for(int j=0;j<4;j++){
   g.media.draw(i,Attack,j*.064f,a-113+j*77,444,1,.92f);
   g.media.draw(i,Cast,j*.123f,a-113+j*77,552,1,.92f);
   g.media.draw(i,Run,j*.124f,a-113+j*77,661,1,.92f);
  }
 }
 capture("art-party");
 BeginTextureMode(g.canvas);
 ClearBackground(col(0x181327));
 int row=0;
 for(int t:{0,1,2,3,4,5,12,13,14,15,16}){
  int x=110+215*(row%6),y=132+174*(row/6);
  g.media.monster(x,y,t,1,2.17,.65f,0,false,false,0,1.32f);
  center(g.world["types"][t][0],x,y+15,20,cream);
  row++;
 }
 row=0;
 for(int t:{8,9,10,11,6}){
  int x=117+247*row++;
  g.media.monster(x,592,t,1,3.5,.68f,0,false,false,0,.98f);
  center(g.world["types"][t][0],x,630,24,monsterHue(t));
 }
 capture("art-bestiary");
 for(string screen:{"login","register","create"}){
  g.go(screen);g.screenAt=-1;
  BeginTextureMode(g.canvas);g.accounts();capture("art-"+screen);
 }
 g.state["h"]={{"dead",0},{"lvl",4}};
 g.state["journey"]={{"won",true},{"kills",{2,2,2,2,2,2}},{"open",{true,true,true,true,true,true}},{"complete",{true,true,true,true,true,true}}};
 g.state["now"]=0;g.clock=GetTime();g.state["regions"]=g.world["maps"];
 g.arrived=-1;
 for(int z=0;z<6;z++){
  g.state["h"]["zone"]=z;
  g.x=710;g.y=495;while(!g.freeAt(g.x,g.y)&&g.x<1400)g.x+=12;
  BeginTextureMode(g.canvas);g.scene();capture("art-region-"+to_string(z));
 }
 g.state["h"]["zone"]=5;
 g.state["types"]=J::array({{{"name","Slime"}}});
 g.state["stats"]={{"effect",""},{"range",362}};
 g.mobs.push_back({0,0,10,20});
 g.target=0;
 auto sample=[&](int i,int id,int a,int b,float progress,bool hit,float size){
  g.role=i;g.spellId=g.impactSpell=std::max(0,id);
  g.state["spells"]=g.world["abilities"][i];
  g.burst=g.magic=id>=0;g.hitDuration=.63f;g.dealt=0;
  auto& spell=g.state["spells"][g.spellId];
  g.windup=g.magic?num(spell,"windup")*.001f:.21f;
  g.x=g.hitFromX=a-(i%2?60:128)*size;g.y=g.hitFromY=b;
  g.mobs[0].drawX=g.impactX=a+(i%2?37:121)*size;
  g.mobs[0].drawY=b;g.impactY=b-21;
  g.hitHue=id<0?g.attackHue():g.spellHue(id);g.contacts.clear();
  g.contacts.push_back({{g.impactX,float(b)},0,1,false});
  g.impactUntil=GetTime()+g.hitDuration*(1-progress);
  g.shot=hit?0:g.windup*(1-progress);
  g.groundCast();
  g.media.monster(g.impactX,b,1,-1,.8,0,0,false);
  g.media.draw(i,g.magic?Cast:Attack,hit?.36:progress*(g.magic?.41:.2),g.x,g.y,1);
  if(!hit)g.castEffect();else g.strikeEffect();
 };
 for(int skill=-1;skill<3;skill++){
  for(int step:{0,1}){
   BeginTextureMode(g.canvas);
   DrawTextureRec(g.terrain.texture,{0,240,1280,-720},{0,0},WHITE);
   DrawRectangle(0,0,1280,720,Fade(col(0x14122d),.62f));
   for(int i=0;i<4;i++){
    int a=320+(i%2)*640,b=214+360*(i/2);
    BeginScissorMode((i%2)*640,(i/2)*360,640,360);
    sample(i,skill,a,b,step?.24f:(i==2&&skill==0?.91f:.78f),step,1);
    string name=skill<0?"Đánh thường":str(g.state["spells"][skill],"name");
    string label=vi(g.world["classes"][i][0])+"    /    "+name;
    int width=widthOf(label,22)+48;
    DrawRectangle(a-width/2,b+79,width,43,Fade(col(ink),.9f));
    center(label,a,b+89,22,g.hitHue);
    EndScissorMode();
   }
   box(638,0,4,720,ink);box(0,358,1280,4,ink);
   capture(string("art-")+(skill<0?"basic":skill==0?"classes":skill==1?"secondary":"ultimate")+(step?"-hit":""));
  }
 }
 g.shot=0;
 // Synthetic boss frames exercise the same warnings and key overlay as the client.
 g.state["types"]=J::array();
 for(auto& t:g.world["types"])g.state["types"].push_back({{"name",t[0]}});
 g.mobs.clear();g.role=1;g.x=3990;g.y=1460;g.impactUntil=0;
 for(auto& s:g.world["spawns"])g.mobs.push_back({s[0],s[1],0,1,0,s[0],s[1]});
 auto& boss=g.mobs[num(g.map()["story"],"boss")];boss.hp=600;boss.maxhp=1352;
 g.state["duel"]={{"cast",{{"name","Hơi thở rồng"},{"duration",1500},{"at",1100},{"areas",J::array({J::array({1,3690,1417,600,86}),J::array({0,3990,1460,96,0})})}}}};
 g.clock=GetTime();BeginTextureMode(g.canvas);g.scene();g.duelHud();capture("boss-windup");
 g.state["duel"]={{"cast",{{"name","Cánh hỏa ngục"},{"duration",1150},{"at",270},{"kind","fire"},{"element","fire"},{"origin",{4160,1440}},{"areas",J::array()}}}};
 for(int i=-2;i<=2;i++){
  float angle=PI+i*.4f;
  g.state["duel"]["cast"]["areas"].push_back({2,4160,1440,4160+580*cosf(angle),1440+580*sinf(angle),25});
 }
 g.clock=GetTime();BeginTextureMode(g.canvas);g.scene();g.duelHud();capture("boss-fan");
 g.state["duel"]["flash"]=g.state["duel"]["cast"];g.state["duel"].erase("cast");g.state["duel"]["flash"]["until"]=295;
 g.clock=GetTime();BeginTextureMode(g.canvas);g.scene();g.duelHud();capture("boss-flash");
 g.state["duel"]={{"prompt",{{"key",1},{"until",1450}}}};
 g.clock=GetTime();BeginTextureMode(g.canvas);g.scene();g.duelHud();capture("boss-counter");
}
