#pragma once
#include "pixel.hpp"
// Four original silhouettes. Hands, shoulders, hood, tassels and foot contacts
// are posed separately, so a change of direction never stretches a frame.
inline void heroPose(Pixels& p,int role,Motion motion,int f,int armor,int glow){
 const int dark=0x19132a,deep=0x29203c,sun=0xffca59,lit=0xfff4c8,skin=0xffcf9e;
 const int cloth[]={0x3a853e,0x3350a3,0x4f3e9b,0x3c355f};
 const int shade[]={0x224734,0x172453,0x2a205f,0x211b38};
 const int mid[]={0x6cbb45,0x657cc7,0x7263c7,0x66558e};
 const int light[]={0xc6ee6b,0xb8dcff,0xaaa4f8,0xab90eb};
 const int trim[]={0xffcb53,0x55d9ff,0xffc551,0x9a4ef4};
 int c=cloth[role],d=shade[role],m=mid[role],hi=light[role],accent=trim[role];
 bool run=motion==Run,move=motion==Walk||run,attack=motion==Attack,cast=motion==Cast;
 bool dodge=motion==Dodge,hurt=motion==Hurt,dead=motion==Death;
 float cycle=f*PI/4;
 int b=move?-(f%4==1||f%4==2?(run?2:1):0):(f==2||f==3||f==4?-1:0);
 int tilt=run?2:dodge?4:0;
 if(hurt){b+=f<4?2:0;tilt=-std::max(0,4-f);}
 if(dead){b+=f*2/3;tilt=-std::min(4,f);}
 if(cast)b-=int(3*sinf(f*PI/7));
 if(attack){const int thrust[]={-1,-2,-1,1,3,2,1,0};tilt+=thrust[f];}
 int flutter=int(roundf(2*sinf(cycle))),tail=(move?3:0)+(run?3:0)+(dodge?5:0);
 int limb=move?int(roundf(sinf(cycle)*(run?5:3))):dodge?3:attack&&f>=3&&f<=5?2:0;
 int edge=glow?glow:accent;
 p.at(tilt,b);
 // Mantle behind the hips.
 p.poly(d,{-4,-16,-9,-13,-14-tail,-5+flutter,-9-tail,-6+flutter,-5,-2,4,-4,5,-14});
 p.poly(c,{-5,-15,-9,-12,-14-tail,-6+flutter,-8,-9,-4,-6,-2,-13});
 p.poly(m,{-5,-15,-9,-12,-13-tail,-7+flutter,-7,-11});
 p.line(-13-tail,-6+flutter,-9-tail,-7+flutter,accent);
 if(role==3){
  p.poly(0x7136b0,{-4,-13,-13,-11,-17-tail,-7+flutter,-12,-8+flutter,-16-tail,-3+flutter,-7,-7});
  p.line(-8,-11,-15-tail,-8+flutter,0xb771ff);
 }
 // Feet with separate swing, knee bend and grounded sole.
 for(int k:{-1,1}){
  int u=k*4+limb*k/2;
  int v=move&&k*cosf(cycle)<-.25f?-abs(limb/2)-1:0;
  if(dodge)v-=k==1?2:0;
  if(dead)v+=k==1?-2:0;
  p.at(0,0);
  p.line(k*3,-7+b,u,-3+v,dark,5);
  p.line(k*3,-7+b,u,-3+v,role==0?0x654035:d,3);
  p.r(u-2,v-4,5,4,0x251b2a);p.r(u-2,v-2,6,2,dark);
  p.r(u-2,v-4,5,2,role==1?0x4e608f:0x634042);
  p.r(u-1,v-4,4,1,role==1?0x9aa7db:0xb3794a);
  p.r(u+1,v-2,2,1,role==1?hi:0xa56643);p.dot(u-1,v-3,accent);
 }
 p.at(tilt,b);
 p.poly(dark,{-6,-17,-8,-7,-3,-4,6,-6,6,-14,3,-17});
 p.poly(c,{-5,-15,-6,-9,0,-6,5,-8,5,-15});
 p.poly(m,{-2,-15,-1,-9,4,-11,4,-16});
 if(role==0){
  p.poly(0x6e4033,{-4,-14,-4,-7,5,-7,4,-15});
  p.line(-4,-9,3,-15,0x412a29,3);p.line(-4,-9,3,-15,0xb0703c);
  p.r(-6,-9,12,2,0x38232d);p.r(-2,-9,3,2,sun);p.dot(-1,-8,dark);
  p.r(-7,-10,3,4,0x875038);p.r(-7,-10,3,1,0xe9a358);
 }else if(role==1){
  p.poly(0x3b558a,{-6,-16,5,-16,5,-10,1,-7,-4,-10});
  p.poly(0x8099c4,{-5,-15,0,-14,-1,-12,-4,-12});p.line(0,-9,4,-11,hi);
  p.r(-4,-8,9,2,0x27223e);p.r(0,-8,3,2,sun);
 }else{
  p.poly(d,{-6,-13,-9,-3,0,-1,8,-4,5,-13});
  p.poly(c,{-3,-13,-6,-4,0,-2,6,-5,4,-13});
  p.poly(m,{-1,-13,0,-6,4,-5,3,-12});
  p.line(-8,-4,0,-2,accent);p.line(0,-2,7,-5,accent);p.line(1,-14,1,-3,accent);
  p.r(-5,-10,11,2,dark);p.jewel(1,-9,1,accent);
 }
 if(armor){
  p.poly(0x24304c,{-5,-16,5,-16,5,-11,1,-8,-4,-10});
  p.poly(armor,{-5,-15,5,-15,4,-12,0,-10,-4,-12});
  p.line(-4,-14,-1,-13,lit);p.r(2,-12,2,1,deep);
 }
 // Arms and a signature on the breastplate.
 p.at(tilt,b);
 int handY=-10+(move?limb/2:0)-(cast?int(3*sin(f*PI/7)):0);
 p.line(-5,-14,-7,handY,dark,5);p.line(-5,-14,-7,handY,armor?armor:m,3);
 p.r(-8,handY,4,3,dark);p.r(-8,handY,3,2,role==3?m:0xf2a873);
 p.r(-7,handY,2,1,role==3?hi:skin);
 if(role==1||armor){
  p.poly(0x252743,{-10,-12,-9,-16,-4,-17,-2,-13,-3,-11,-9,-10});
  p.poly(armor?armor:0x8ca5dc,{-9,-12,-8,-16,-5,-16,-3,-13,-5,-12});
  p.line(-8,-15,-5,-16,0xebf7ff);
  p.r(-8,-12,3,1,0x556bad);
 }
 if(role==1){p.oval(1,-12,2,2,0x77f6ff);p.oval(2,-13,1,1,0x244f8c);p.dot(0,-11,lit);}
 if(role==3)p.jewel(1,-13,2,0x974bff);
 // Wind-blown sash.
 int sash=role==1?0xdd3046:role==0?m:role==2?0x433083:0x6b32ad;
 if(role!=2){
  int v=-14+flutter-(dodge?3:0);
  p.poly(role==1?0x841f3b:d,{-3,-17,-13,-16,-19-tail,v+4,-15-tail,v+3,-17-tail,v+6,-6,-12});
  p.poly(sash,{-3,-18,-12,-16,-18-tail,v+3,-11,-13,-5,-14});
  p.line(-6,-17,-12,-16,role==1?0xff7970:hi);
 }
 int head=tilt+(dodge?2:0);
 p.at(head,b+(hurt?1:0));
 // Side locks, face, fringe, expression.
 p.oval(0,-23,9,8,dark);p.oval(2,-22,7,6,0xd98163);p.r(-3,-25,12,8,skin);
 p.r(-1,-23,10,5,0xffdbac);p.r(-6,-21,3,3,0xe6906b);p.dot(-5,-20,skin);
 int hair=role==0?0x713925:role==1?0x193668:role==2?0x6c66ab:0x9090b6;
 int hairHi=role==0?0xc87939:role==1?0x3767c4:0xa9a8ec;
 p.poly(hair,{-8,-22,-7,-29,0,-32,9,-28,8,-23,5,-26,2,-23,2,-26,-2,-22,-3,-19,-6,-19});
 p.line(-4,-25,0,-28,hairHi,2);p.line(4,-26,6,-27,hairHi);
 bool blink=(hurt&&f<3)||dead||(motion==Idle&&f==7);
 for(int k:{0,6}){
  if(blink){p.line(k,-20,k+2,-20,dark);continue;}
  p.r(k,-23,2,4,dark);p.dot(k+1,-23,0xfffbcb);
  p.dot(k,-20,role==0?0x227744:role==3?0x992ae3:0x27468e);
  if(attack||cast)p.line(k-1,-24,k+1,-23,dark);
 }
 p.r(-2,-19,2,1,0xfaab7f);p.dot(8,-19,0xf9a078);
 if(role==0||role==3){
  // Deep hood, asymmetric crown and two-tone piping.
  p.poly(d,{-11,-20,-10,-28,-5,-33,0,-35,6,-32,11,-24,10,-18,8,-23,4,-27,-3,-23,-5,-18,-10,-17});
  p.poly(c,{-12,-21,-10,-28,-5,-33,0,-34,6,-31,10,-24,5,-28,0,-27,-5,-23,-7,-19});
  p.poly(m,{-10,-24,-7,-30,-2,-33,1,-33,4,-31,-3,-29});
  p.line(-8,-27,-4,-31,hi);p.line(-4,-31,0,-32,hi);
  p.line(-6,-20,3,-28,accent,2);p.line(3,-28,9,-24,accent,2);
  p.line(-4,-23,3,-28,role==3?0xc593ff:lit);
  if(role==0){
   p.poly(0xe8ac58,{-9,-26,-12,-27,-14,-34,-9,-31,-9,-34,-6,-29});
   p.line(-13,-33,-8,-28,lit,2);p.line(-9,-32,-8,-29,0xffffff);p.jewel(-7,-27,1,gold);
   p.poly(0x367637,{-7,-18,0,-17,8,-18,5,-14,-2,-13});
   p.line(-5,-17,2,-16,hi);p.line(2,-16,7,-17,m);p.jewel(-4,-15,1,sun);
  }else{
   p.poly(dark,{-6,-20,1,-18,8,-20,8,-16,2,-14,-4,-16});
   p.line(-4,-19,2,-18,0x4b4165);p.line(2,-18,8,-19,0x78619b);
   p.line(-6,-30,-3,-27,accent,2);p.line(-2,-32,1,-29,m);
   p.line(-10,-24,-11,-20,0x53ced8);
  }
 }else if(role==1){
  p.poly(0x152452,{-10,-20,-9,-25,-12,-25,-8,-29,-10,-34,-4,-32,-1,-35,3,-33,7,-34,6,-31,11,-30,9,-26,11,-25,9,-21,7,-26,2,-24,3,-28,-2,-24,-5,-25,-5,-19});
  p.poly(0x274d9a,{-9,-25,-6,-28,-8,-32,-3,-30,0,-34,4,-32,7,-32,3,-28,-1,-26,-2,-28,-6,-23});
  p.poly(0x426cc9,{-7,-29,-2,-30,1,-33,4,-32,-2,-28});
  p.line(-4,-29,0,-31,0x80b2ff);p.line(4,-29,8,-30,0x4982de);
  p.line(-7,-24,-6,-21,0x436cc0,2);
  p.poly(0xa6203a,{-7,-19,-2,-17,9,-18,6,-14,-2,-13,-7,-15});
  p.line(-5,-17,2,-16,0xff5449,2);p.line(2,-16,8,-17,0xff6a5d);
 }else{
  p.poly(hair,{-8,-26,-5,-21,-5,-15,-9,-11,-11,-13,-8,-16});
  p.line(-8,-23,-7,-17,hairHi,2);p.line(-7,-17,-10,-13,hi);
  p.poly(d,{-15,-23,-11,-27,-7,-29,-2,-37,-6,-37,-11,-33,-9,-38,-4,-41,3,-40,10,-29,14,-26,13,-23,6,-26,-5,-25});
  p.poly(c,{-11,-27,-7,-30,-3,-37,-9,-35,-4,-40,2,-39,8,-29,0,-29});
  p.poly(m,{-7,-30,-3,-37,-5,-39,0,-38,2,-34,-2,-29});
  p.line(-8,-29,7,-31,0xe48c3e,2);
  p.line(-12,-25,-2,-28,sun,2);p.line(-2,-28,8,-28,sun,2);
  p.line(8,-28,13,-25,sun,2);p.star(3,-32,3,0xffde72);p.dot(3,-32,0xffffff);
  p.star(-10,-34+flutter/2,1,lit);p.jewel(-3,-15,2,sun);
 }
 // Hand pivots follow the attack anticipation, release and recovery frames.
 const int reach[]={-1,-2,-2,1,3,3,2,1};
 int u=tilt+(role==2?14:role==1?10:9)+(attack||cast?reach[f]:0),v=b-10+(move?-limb/3:0);
 if(cast)v-=int(5*sin(f*PI/7));
 if(motion==Drink||motion==Talk)v-=int(5*sin(f*PI/7));
 p.at();
 p.line(tilt+4,b-12,u,v,dark,5);p.line(tilt+4,b-12,u,v,m,3);
 if(role==2){p.line(tilt+7,b-10,u-2,v+1,c,4);p.line(u-3,v-1,u-3,v+2,sun,2);}
 if(motion==Drink){
  p.r(u-2,v-5,5,6,0xcc3151);p.r(u-1,v-7,3,2,lit);p.r(u-1,v-5,1,4,0xffaf8c);
 }else if(role==0){
  int pull=attack||cast?(f<4?f+1:0):0;
  const int bend[]={0,2,3,5,5,6,6,6,6};
  p.at(u+1,v);
  for(int k:{-1,1}){
   for(int i=0;i<=8;i++){
    p.r(bend[8-i]-5,k*i,2,1,0x693634);
    p.dot(bend[8-i]-4,k*i,glow?glow:0xe8993e);
   }
   p.line(-5,k*8,-3-pull,0,0xf9efb3);
   p.jewel(-5,k*8,1,edge);
  }
  p.line(-5-pull,0,7-pull,0,lit);p.jewel(7-pull,0,1,glow?glow:0x8bf276);
 }else if(role==2){
  p.at(u,v);
  int angle=attack?reach[f]:cast?2:1;
  p.line(-angle,8,angle,-10,0x3e263a,3);p.line(-angle,8,angle,-10,0xd57739);
  p.line(0,-1,angle,-9,sun);p.jewel(-angle,8,1,sun);
  p.oval(angle,-10,4,4,0x553678);p.oval(angle,-10,3,3,0x241e5c);
  p.jewel(angle,-10,2,glow?glow:0x83f5ff);p.dot(angle,-11,lit);
  p.star(angle-3,-13,1,sun);p.line(angle+2,-7,angle+4,-11,sun);
  p.line(angle-2,-7,angle-4,-11,sun);p.jewel(angle,-6,1,sun);
 }else{
  auto blade=[&](int a,int b,int side){
   float swing[]={-1.38f,-1.92f,-1.71f,-.84f,.04f,.61f,.20f,-.47f};
   float rad=attack||cast?swing[side<0?7-f:f]:(role==1?-1.04f:-.62f);
   int len=role==1?15:10;
   p.at(a,b,side);
   auto cut=[&](int from,int end,int offset,int hue,int w){
    auto xx=[&](int n){return int(roundf(n*cosf(rad)-offset*sinf(rad)));};
    auto yy=[&](int n){return int(roundf(n*sinf(rad)+offset*cosf(rad)));};
    p.line(xx(from),yy(from),xx(end),yy(end),hue,w);
   };
   int light=glow?glow:role==1?0xbceaff:0x67f4ef;
   cut(-2,3,0,0x7e3e33,2);cut(3,len-1,0,role==1?0x4263a3:0x4e379a,role==1?5:3);
   cut(3,len,0,light,role==1?3:2);cut(5,len,-1,lit,1);cut(len,len+1,0,lit,1);
   int ax=roundf(3*cosf(rad)),ay=roundf(3*sinf(rad));
   p.line(ax-ay,ay+ax,ax+ay,ay-ax,sun,2);p.jewel(ax,ay,1,edge);
  };
  blade(u,v,1);if(role==3)blade(tilt-7,b+handY,-1);
 }
 p.at();p.r(u-1,v-1,3,3,0xcb7253);p.r(u-1,v-1,3,2,skin);p.dot(u,v-1,lit);
}
