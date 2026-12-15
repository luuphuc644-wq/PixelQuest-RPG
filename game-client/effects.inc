 // Cast and impact are separate. Contact effects follow the server reply.
 float launchX=0,launchY=0;
 int aura(){
  const int tint[]={0x57f8c9,0xff943b,0xc18aff,0xff4779};
  return tint[role];
 }
 void flare(Vector2 at,int hue,float size,float alpha){
  DrawCircleGradient(at.x,at.y,size*2,Fade(col(hue),.45f*alpha),BLANK);
  for(int k=0;k<4;k++){
   float theta=k*PI/2;
   Vector2 a={cosf(theta),sinf(theta)};
   DrawTriangle({at.x-a.y*size*.23f,at.y+a.x*size*.23f},
                {at.x+a.x*size,at.y+a.y*size},
                {at.x+a.y*size*.23f,at.y-a.x*size*.23f},Fade(WHITE,alpha));
  }
 }
 void ribbon(Vector2 a,Vector2 b,float width,int hue,float alpha=1){
  if(hypotf(a.x-b.x,a.y-b.y)<.1f)return;
  DrawLineEx(a,b,width*2,Fade(col(hue),.23f*alpha));
  DrawLineEx(a,b,width,Fade(col(hue),alpha));
  DrawLineEx(a,b,std::max(1.f,width*.31f),Fade(WHITE,alpha));
 }
 void sigil(float a,float b,float phase,float alpha){
  for(float r:{33.f,44.f})DrawRing({a,b},r,r+2,0,360,40,Fade(col(0xe7ceff),alpha));
  for(int j=0;j<6;j++){
   float u=phase+j*PI/3,v=u+2*PI/3;
   Vector2 pt={a+cosf(u)*33,b+sinf(u)*33};
   DrawLineEx(pt,{a+cosf(v)*33,b+sinf(v)*33},2,Fade(col(0xd4a1ff),alpha));
   DrawPoly({a+cosf(u)*44,b+sinf(u)*44},4,5,0,Fade(WHITE,alpha));
  }
 }
 void castEffect(){
  auto& m=mobs[target];
  float f=std::clamp(1-shot/(magic?.23f:.15f),0.f,1.f);
  float vx=m.drawX-launchX,vy=m.drawY-launchY;
  float len=std::max(1.f,hypotf(vx,vy)),ex=vx/len,ey=vy/len;
  int style=magic?role:num(state["stats"],"type");
  int hue=magic?aura():style==0?mint:style==1?gold:style==2?0xdfb1ff:0xff8394;
  auto point=[&](float along,float side){
   return Vector2{launchX+along*ex-side*ey,launchY-21+along*ey+side*ex};
  };
  if(style==1||style==3){
   float start=atan2f(ey,ex)*RAD2DEG-124+f*177;
   int sweep=magic?135:96;
   for(int i=0;i<12;i++){
    float radius=(magic?54:35)+9*f;
    float ang=start-i*sweep/12.f;
    DrawRing({x,y-22},radius-1-i*.13f,radius+1+(12-i)*(magic?.86f:.43f),ang-sweep/12.f,ang,5,Fade(col(i<3?cream:hue),1.f-i*.075f));
   }
   if(magic&&role==1)for(int j=-1;j<=1;j++)
    ribbon(point(12,0),point(len*f,j*13*f),4,hue,.86f);
   if(magic&&role==3)for(int k:{-1,1})
    ribbon(point(0,k*23),point(len*f,k*(23-f*47)),5,hue);
  }else if(role==2&&magic){
   sigil(m.drawX,m.drawY-22,f*1.2f,.97f);
   Vector2 fall={m.drawX+48*(1-f),m.drawY-21-195*(1-f)};
   ribbon({fall.x+24,fall.y-98},fall,13,hue);
   flare(fall,hue,24,1);
   for(int k:{-1,1})ribbon({fall.x+17*k+12,fall.y-48},{fall.x+17*k,fall.y},3,hue);
  }else{
   float d=std::max(1.f,f*len);
   Vector2 head=point(d,0);
   ribbon(point(std::max(0.f,d-(magic?130:42)),0),head,magic?9:4,hue);
   if(style==0){
    for(int k:{-1,1}){
     ribbon(point(d-17,k*10),head,magic?5:2,hue);
     if(magic)for(int i=0;i<8;i++){
      float u=i/8.f,v=(i+1)/8.f;
      auto trail=[&](float h){return point(d*h,k*18*sinf(2*PI*h)*sinf(PI*h));};
      ribbon(trail(u),trail(v),3,hue,.77f);
     }
    }
   }
   flare(head,hue,magic?16:8,1);
  }
 }
 void strikeEffect(){
  float f=std::clamp(float((impactUntil-GetTime())/(burst?.53:.29)),0.f,1.f);
  float u=1-f,px=impactX,py=impactY;
  int hue=aura();
  float r=(burst?67:26)*(1-f*f)+6;
  DrawCircleGradient(px,py,r+28,Fade(col(hue),f*.68f),BLANK);
  if(burst){
   if(role==0){
    float dir=atan2f(py-launchY+21,px-launchX);
    for(int i=-2;i<=2;i++){
     float tx=cosf(dir+i*.27f),ty=sinf(dir+i*.27f);
     ribbon({px+r*tx*.2f,py+r*ty*.2f},{px+(r+32)*tx,py+(r+32)*ty},6*f,hue,f);
    }
   }else if(role==1){
    for(int i=0;i<9;i++){
     float a=i*PI*2/9;
     float xx=px+r*cosf(a),yy=py+18+r*.48f*sinf(a);
     float h=f*(32+12*(i%3));
     ribbon({px,py+18},{xx,yy},4,hue,f);
     DrawTriangle({xx-11*f,yy},{xx+10*f,yy},{xx+9*cosf(a),yy-h},Fade(col(0xba4932),f));
     ribbon({xx-8*f,yy},{xx+9*cosf(a),yy-h},5,hue,f);
    }
   }else if(role==2){
    sigil(px,py,u*2.3f+1,f);
    ribbon({px+62*f,py-247*f},{px,py},17*f,hue,f);
    for(int i=0;i<6;i++)flare({px+r*cosf(i*PI/3+u),py+r*sinf(i*PI/3+u)},hue,13*f,f);
   }else{
    for(int k:{-1,1}){
     float d=36+r*.59f;
     ribbon({px-d,py-k*d*.8f},{px+d,py+k*d*.8f},13*f,hue,f);
     ribbon({px-d-5,py-k*d*.8f+9},{px+d-5,py+k*d*.8f+9},3,hue,f);
    }
   }
  }
  flare({px,py},hue,(burst?39:19)*f*f,f);
  for(int i=0;i<(burst?18:7);i++){
   float a=i*2.39996f,k=r*(.47f+i%6*.13f);
   DrawRectangle(px+k*cosf(a),py+k*sinf(a)+23*u*u,2+i%5,2+i%4,Fade(col(i%3?hue:cream),f));
  }
  if(zone()&&dealt>0){
   int top=py-116+40*f;
   center("-"+to_string(dealt),px+1,top+2,24,0x19132d);
   center("-"+to_string(dealt),px,top,24,burst?gold:cream);
  }
 }
 void motionEffect(){
  if(motion==Hurt&&hold>GetTime()){
   float f=(hold-GetTime())/.23f;
   for(int k=0;k<8;k++){
    float u=k*PI/4,d=42-20*f;
    ribbon({x+d*cosf(u),y-20+d*sinf(u)},{x+(d+9)*cosf(u),y-20+(d+9)*sinf(u)},3,0xff5569,f);
   }
  }
  if(dash>0)for(int j=-2;j<=2;j++){
   float extent=40+17*cosf(j*3.f);
   Vector2 start={x-dy*j*9,y-18+dx*j*9};
   ribbon(start,{start.x-dx*extent,start.y-dy*extent},4,0x7dcffd,.73f);
  }
  if(anim>0&&dash<=0)for(int k=0;k<5;k++){
   float f=fmodf(anim*.3f+k*.2f,1.f);
   DrawRectangle(x-dx*30*f+sinf(k*4.f)*6,y-dy*30*f-9*f,5,4,Fade(col(cream),(1-f)*.45f));
  }
 }
