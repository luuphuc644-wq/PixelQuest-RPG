// Offline art review. No authentication, game actions or saved characters.
void renderGallery(Game& g){
 auto capture=[&](string name){
  EndTextureMode();
  Image out=LoadImageFromTexture(g.canvas.texture);ImageFlipVertical(&out);
  if(!ExportImage(out,(".deps/"+name+".png").c_str()))throw std::runtime_error("Gallery export failed");
  UnloadImage(out);
 };
 for(string screen:{"login","register","create"}){
  g.go(screen);g.screenAt=-1;
  BeginTextureMode(g.canvas);g.accounts();capture("art-"+screen);
 }
 g.state["h"]={{"dead",0},{"lvl",4}};
 g.state["journey"]={{"won",true},{"kills",{2,2,2,2,2,2}},{"open",{true,true,true,true,true,true}}};
 g.state["now"]=0;g.clock=GetTime();g.state["regions"]=g.world["maps"];
 g.arrived=-1;
 for(int z=0;z<6;z++){
  g.state["h"]["zone"]=z;
  g.x=710;g.y=495;while(!g.freeAt(g.x,g.y)&&g.x<1400)g.x+=12;
  BeginTextureMode(g.canvas);g.scene();capture("art-region-"+to_string(z));
 }
 g.state["h"]["zone"]=5;
 g.state["types"]=J::array({{{"name","Slime"}}});
 g.mobs.push_back({0,0,10,20});
 g.target=0;g.burst=true;g.magic=true;g.dealt=0;
 BeginTextureMode(g.canvas);
 DrawTextureRec(g.terrain.texture,{0,240,1280,-720},{0,0},WHITE);
 DrawRectangle(0,0,1280,720,Fade(col(0x14122d),.52f));
 for(int i=0;i<4;i++){
  g.role=i;
  float a=303+(i%2)*630,b=235+335*(i/2);
  g.x=g.launchX=a-(i%2?63:128);g.y=g.launchY=b;
  g.mobs[0].drawX=g.impactX=a+(i%2?18:110);
  g.mobs[0].drawY=b;g.impactY=b-21;
  g.impactUntil=GetTime()+.4;g.shot=.04f;
  g.media.draw(i,Cast,.19,g.x,g.y,1,2);
  monster(g.impactX,b,0,0,false);
  g.castEffect();g.strikeEffect();
  center(vi(g.world["classes"][i][0])+"    /    "+vi(g.world["classes"][i][6]),a,b+52,24,cream);
 }
 capture("art-classes");
 // Synthetic boss frames exercise the same warnings and key overlay as the client.
 g.state["types"]=J::array();
 for(auto& t:g.world["types"])g.state["types"].push_back({{"name",t[0]}});
 g.mobs.clear();g.role=1;g.x=3990;g.y=1460;g.impactUntil=0;
 for(auto& s:g.world["spawns"])g.mobs.push_back({s[0],s[1],0,1,0,s[0],s[1]});
 auto& boss=g.mobs[num(g.map()["story"],"boss")];boss.hp=600;boss.maxhp=1352;
 g.state["duel"]={{"cast",{{"name","Hơi thở rồng"},{"duration",1500},{"at",1100},{"areas",J::array({J::array({1,3690,1417,600,86}),J::array({0,3990,1460,96,0})})}}}};
 g.clock=GetTime();BeginTextureMode(g.canvas);g.scene();g.duelHud();capture("boss-windup");
 g.state["duel"]={{"prompt",{{"key",1},{"until",1450}}}};
 g.clock=GetTime();BeginTextureMode(g.canvas);g.scene();g.duelHud();capture("boss-counter");
}
