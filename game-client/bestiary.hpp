#pragma once
#include "pixel.hpp"
inline bool bossType(int t){return t==6||(t>=8&&t<=11);}
inline int monsterHue(int t){
 static const int colors[]={0x9ded65,0xffda5d,0xff9163,0x93efff,0xf1c14d,0xe073ff,0xff662e,
  0xffd070,0x68ffdf,0x61d3ff,0xff9b3d,0xff5789,0xacf549,0x71deff,0xb990ff,0xff613b,0xffc564};
 return colors[t];
}
namespace Bestiary {
constexpr int night=0x191429,coal=0x322541,iron=0x535072,steel=0x8d9aba,silver=0xdde5ef,
 bronze=0xa05738,amber=0xf1a436,shine=0xffef9c,white=0xfffbee;
struct Pose {
 Pixels& p;
 int t,f;
 bool cast;
 int pulse,step,lift,eye;
 Pose(Pixels& pose,int type,int frame,bool ready):p(pose),t(type),f(frame),cast(ready){
  pulse=int(roundf(2*sinf(f*PI/4)));
  step=cast?0:pulse;lift=cast?f/2:0;
  eye=cast?0xfff08b:monsterHue(t);
 }
 void embers(int x,int y,int w,int tone){
  p.at(x,y);
  for(int j=0;j<5;j++){
   int k=(f*2+j*5)%15;
   p.jewel((j*11+k/4)%(w*2)-w,-k-1,(k<6?1:0),k<10?tone:white);
  }
 }
 void ooze(){
  // Slime grows a crystalline carapace and swells before it spits.
  int h=10+abs(step)+lift;
  p.at(0,0);
  p.oval(0,-6,13,6,0x155449);p.oval(0,-h,11,h-3,0x137361);
  p.oval(-2,-h-2,9,h-4,0x48bd61);
  p.oval(-3,-h-5,7,4,0x99ee62);p.r(-7,-h-7,6,2,0xf0ffae);
  for(int k:{-1,1}){
   p.at(0,-h,k);
   p.poly(0x184844,{5,-4,11,-12-lift,10,-4,7,-1});
   p.line(6,-4,10,-10-lift,0xdffd90,2);
   p.oval(4,0,3,3,0x163340);p.line(1,-3,7,-5,0x142437,2);
   p.r(4,-1,2,3,eye);
   p.oval(9,h-3,4,2,0x2cb470);
   p.r(7,h-4,5,1,0x98e95c);
  }
  p.at(0,-h);p.jewel(0,-5,2,0xddeb59);
  p.oval(0,4,cast?5:3,cast?4:1,0x272542);
  if(cast){p.oval(1,4,4,3,eye);p.star(1,3,2,white);}
 }
 void skirmisher(){
  bool bone=t==3;
  int body=bone?0xc7b79a:0x78a443,light=bone?0xffefbd:0xa5d552,trim=bone?0x4597b3:0xe25430;
  int y=-1-abs(step)/2;
  p.at();
  for(int s:{-1,1}){
   int u=4*s+step*s,v=(s*pulse>0&&!cast)?-2:0;
   p.line(3*s,-9,u,v-2,night,4);p.line(3*s,-9,u,v-2,body,2);
   p.r(u-2,v-3,6,3,0x553540);p.r(u-1,v-3,4,1,bronze);
  }
  p.at(0,y);
  p.poly(0x55253c,{-6,-17,-14,-12-pulse,-10,-12,-11,-6,-5,-9,6,-8,6,-15});
  p.line(-6,-15,-13,-12-pulse,trim,2);p.r(-6,-15,12,9,coal);
  if(bone)for(int i=0;i<3;i++)p.line(-4,-14+i*2,3,-13+i*2,body);
  else {p.r(-5,-14,9,6,bronze);p.line(-5,-9,4,-14,night,2);}
  p.r(-6,-8,12,2,night);p.r(0,-8,3,2,amber);
  p.r(-8,-16,6,4,iron);p.line(-7,-16,-3,-17,steel);
  p.oval(0,-22,9,7,body);p.oval(2,-22,7,6,light);
  if(bone){
   p.r(-3,-19,10,5,body);p.r(0,-17,7,2,light);
   p.line(2,-19,2,-18,coal);for(int i=1;i<7;i+=2)p.dot(i,-15,coal);
   p.poly(iron,{-10,-21,-9,-29,-3,-32,6,-30,11,-24,3,-26,-7,-25});
   p.line(-9,-25,9,-26,steel,2);p.line(-6,-29,0,-31,silver);
   p.poly(trim,{-4,-30,-6,-34,-13,-30-pulse,-7,-31,0,-29});
  }else{
   for(int s:{-1,1}){
    p.at(0,y,s);p.poly(body,{6,-26,15,-29,11,-22,6,-20});p.line(9,-23,13,-27,0xd49052);
   }
   p.at(0,y);p.poly(0x632638,{-10,-23,-8,-30,-4,-33,5,-32,10,-25,5,-26,-5,-24});
   p.poly(trim,{-9,-25,-7,-30,-2,-32,4,-31,7,-27,1,-28});
   p.line(-6,-29,0,-31,0xff8c49);p.r(-7,-19,14,4,0x452738);
   p.r(-5,-18,11,1,0xad5343);p.r(5,-21,4,2,body);p.dot(-8,-20,amber);
  }
  for(int i:{-3,4}){p.oval(i,-22,2,2,night);p.r(i,-22,2,2,eye);}
  p.line(-6,-25,0,-23,night,2);p.line(3,-23,8,-25,night,2);
  p.line(-6,-13,5,-10-lift,coal,4);p.line(-6,-13,4,-10-lift,body,2);
  p.at(10,y-11-lift);
  if(bone){
   int tip=cast?-5:9;
   p.line(-12,5,8,-tip,bronze,3);p.line(-11,4,8,-tip-1,amber);
   p.poly(steel,{5,-tip-2,14,-tip+(cast?1:-7),9,-tip+3,6,-tip+3});
   p.line(5,-tip-2,14,-tip+(cast?1:-7),silver);
  }else{
   for(int s:{-1,1}){
    p.line(-3,s*9,3,s*4,bronze,3);p.line(3,s*4,4,0,amber,2);
    p.line(-3,s*9,-5-lift,0,0xffd598);
   }
   p.line(-8-lift,0,10-lift,0,shine);p.jewel(10-lift,0,2,eye);
  }
  p.r(-2,-1,4,4,body);p.r(-2,-1,4,1,light);
 }
 void beast(){
  const bool elder=t==8;
  int y=-(elder?22:13)-abs(step)+(cast?2:0);
  int coat=elder?0x374080:0x483450,fleck=elder?0x66c6cb:0x995049,lit=elder?0xd2ffff:0xffc481;
  int radius=elder?20:12;
  p.at(0,y);
  for(int j=0;j<(elder?3:1);j++){
   int tip=radius+14+(elder?7:0),q=-6-j*8+pulse*2-lift*2;
   p.poly(coat,{-radius+5,-3,-tip+7,q-3,-tip-4,q-9,-tip,q+1,-tip+8,q+7,-radius+3,5});
   p.poly(fleck,{-radius,-2,-tip+7,q-3,-tip-4,q-9,-tip,q,-tip+6,q+3});
   p.line(-tip-3,q-8,-tip+5,q-2,lit,2);
  }
  p.oval(0,1,radius,elder?13:8,coat);
  p.line(-radius+5,-4,5,-9,fleck,3);
  for(int k:{-1,1})for(int j:{-1,1}){
   int u=k*(radius-4)+j*step*2,v=(step*j>0?-3:0);
   p.at();
   p.line(k*(radius-5),y,u,v-5,night,elder?10:6);
   p.line(k*(radius-5),y,u,v-5,j==1?coat:coal,elder?7:4);
   p.r(u-2,v-5,elder?10:6,5,coat);p.r(u-1,v-2,elder?9:6,2,fleck);
   if(elder){p.r(u-3,v-9,8,3,amber);p.r(u-2,v-9,6,1,shine);p.r(u+4,v-3,2,3,lit);}
  }
  int sc=elder?2:1;
  int a=radius-4+lift,b=y-(elder?9:5)-lift*2;
  p.at(a,b);
  if(elder){
   for(int k:{-1,1}){
    p.at(a,b,k);
    // Branching moonstone antlers with lit outer edges.
    p.line(7,-12,17,-19,0x258990,5);p.line(17,-19,21,-32+lift,0x258990,4);
    p.line(17,-20,26,-25,0x258990,3);
    p.line(14,-17,12,-28+lift,0x258990,3);
    p.line(7,-13,17,-20,lit,2);p.line(17,-20,21,-32+lift,eye,2);
    p.line(17,-21,26,-26,lit);p.line(12,-27+lift,14,-19,lit);
    p.jewel(20,-31+lift,2,eye);
   }
   p.at(a,b);p.poly(0x253561,{-16,-12,-24,-4,-20,0,-26,6,-17,4,-22,13,-10,8,-5,18,10,12,13,-6,0,-14});
   p.poly(fleck,{-17,-9,-23,-4,-18,-4,-22,3,-16,1,-18,8,-9,4,-5,12,1,4,6,-9});
   p.line(-19,-4,-11,-9,lit,2);p.line(-14,7,-4,12,amber,3);
   p.jewel(-5,11,4,0x4bead9);
  }
  for(int s:{-1,1}){
   p.at(a,b,s);p.poly(coat,{sc*2,-sc*6,sc*9,-sc*12,sc*8,-sc*2,sc*4,0});
   p.line(sc*5,-sc*5,sc*8,-sc*10,fleck,2*sc);
  }
  p.at(a,b);p.oval(0,0,8*sc,7*sc,coat);
  p.poly(fleck,{-7*sc,-6*sc,0,-9*sc,7*sc,-6*sc,3*sc,-4*sc,0,0,-3*sc,-4*sc});
  for(int k:{-1,1}){
   p.at(a,b,k);p.line(sc,-sc,6*sc,-3*sc,night,sc*4);
   p.line(2*sc,-sc,5*sc,-2*sc,eye,sc*2);
   p.dot(4*sc,-2*sc,white);
  }
  p.at(a,b);p.oval(3*sc,4*sc,6*sc,3*sc,lit);p.r(5*sc,sc,5*sc,2*sc,night);
  p.r(sc,4*sc,8*sc,(cast?5:2)*sc,night);
  for(int v:{2,6})p.poly(white,{v*sc,4*sc,(v+2)*sc,4*sc,(v+1)*sc,7*sc});
  if(elder){p.jewel(0,-11,4,amber);p.jewel(0,-11,3,eye);p.star(0,-11,2,white);}
 }
 void sentry(){
  const bool orc=t==4,brass=t==16;
  int metal=orc?0x6e5160:brass?0xc06a34:0x4b376c;
  int rim=orc?0xbb9291:brass?0xffce66:0x938cc6;
  int dark=brass?0x713646:0x292037;
  int skin=orc?0x83af53:metal,trim=orc?0xc03933:brass?0x64dbcf:0xd93d72;
  for(int s:{-1,1}){
   int a=6*s+step*s,v=s*step>0?-2:0;
   p.at(a,v);
   p.r(-3,-10,7,10,dark);p.r(-3,-7,6,4,metal);p.r(-3,-3,8,3,coal);
   p.r(-1,-3,5,1,rim);p.r(-2,-7,4,1,rim);
  }
  int b=-abs(step)/2;
  p.at(0,b);
  p.poly(0x5e1a3a,{-8,-22,-17,-16,-20,-5+pulse,-12,-9,-8,-6,7,-20});
  p.line(-8,-22,-16,-16,trim,3);
  p.r(-10,-20,20,13,dark);p.poly(metal,{-9,-21,10,-21,8,-13,3,-10,-8,-13});
  p.line(-7,-17,2,-13,rim,2);p.line(2,-13,8,-16,rim,2);p.jewel(2,-13,2,eye);
  p.r(-9,-10,18,3,night);p.r(0,-10,4,3,amber);p.r(1,-9,2,1,coal);
  for(int s:{-1,1}){
   p.at(10*s,b,s);
   p.r(-1,-20,5,10,skin);p.r(0,-15,6,5,dark);
   p.r(0,-15,6,2,rim);p.oval(3,-10,3,3,skin);
   p.poly(dark,{-6,-18,-3,-25,3,-25,8,-19,6,-16,-4,-16});
   p.poly(metal,{-5,-18,-2,-24,3,-24,6,-19,4,-18});
   p.line(-2,-24,2,-24,rim,2);p.line(-5,-18,5,-18,rim);
   p.poly(silver,{0,-23,6,-29,4,-21});p.r(4,-21,1,2,shine);
  }
  p.at(0,b);
  p.oval(0,-28,10,9,skin);
  if(orc){
   p.poly(skin,{-10,-27,-17,-32,-11,-24,-5,-22,6,-22,14,-31,8,-29});
   p.poly(trim,{-6,-34,-10,-39,-3,-37,1,-42,5,-34});
   p.r(-7,-26,16,7,0x639144);p.r(-5,-23,13,2,0x412732);
   for(int s:{-1,1})p.poly(shine,{s*6,-21,s*7,-26,s*4,-21});
   p.line(-6,-34,6,-34,0xadcc61,2);
   p.r(-1,-26,5,2,0xb7d75e);
  }else{
   p.poly(dark,{-12,-22,-11,-34,-5,-39,6,-39,11,-34,11,-22,4,-19,-5,-19});
   p.poly(metal,{-10,-25,-10,-33,-5,-38,5,-38,10,-33,10,-25,3,-23,-4,-24});
   p.line(-7,-35,-4,-37,rim,2);p.line(-4,-37,3,-37,rim);
   for(int s:{-1,1}){
    p.at(0,b,s);
    p.poly(rim,{7,-31,14,-39,12,-29,8,-26});
    p.line(10,-31,14,-38,shine);
   }
   p.at(0,b);p.r(-9,-30,19,5,night);p.r(-5,-24,12,3,metal);
   for(int i=-3;i<7;i+=3)p.r(i,-24,1,3,night);
   p.r(0,-37,3,9,rim);p.jewel(1,-34,2,trim);
  }
  for(int s:{-1,1}){
   p.at(1,b,s);p.line(2,-28,7,-30,night,4);p.line(2,-27,6,-28,eye,2);
  }
  p.at(14,b-11-lift*3);
  if(orc){
   p.line(-3,6,4,-14,night,4);p.line(-3,6,4,-14,bronze,2);
   p.r(-3,-23,15,11,dark);p.r(-3,-22,14,8,steel);p.r(-2,-21,10,5,iron);
   p.r(-2,-22,11,1,silver);p.r(2,-23,4,11,bronze);p.jewel(4,-18,2,amber);
  }else if(brass){
   p.poly(dark,{-9,-10,0,-15,10,-11,9,3,0,10,-9,3});
   p.poly(rim,{-8,-9,0,-13,9,-10,8,2,0,8,-8,2});
   p.poly(metal,{-6,-8,0,-10,7,-9,6,1,0,6,-6,1});
   p.jewel(0,-3,6,dark);p.jewel(0,-3,4,trim);p.star(0,-3,2,white);
   for(int k:{-6,6})p.r(k,-8,2,2,shine);
  }else{
   p.line(-5,5,3,-5,bronze,3);p.line(-3,-8,6,-2,amber,3);
   p.poly(iron,{-1,-8,10,-26,12,-17,6,-5,3,-3});
   p.line(3,-6,10,-24,silver,2);p.line(6,-7,11,-18,eye,2);
   p.jewel(2,-6,2,trim);
  }
 }
 void spirit(){
  const bool witch=t==12,wisp=t==13,reaper=t==14;
  int coat=witch?0x315c47:wisp?0x366eb5:reaper?0x483569:0xb33342;
  int trim=witch?0x88be48:wisp?0x82dfff:reaper?0xad58d6:0xff9531;
  int b=-3-pulse-lift;
  p.at(0,b);
  if(wisp){
   p.poly(0x4c5192,{0,-34,11,-20,0,-4,-11,-20});
   p.poly(trim,{0,-32,9,-20,0,-6,-8,-20});
   p.poly(white,{0,-31,3,-21,0,-11,-3,-19});
   p.r(-6,-20,13,6,0x293574);
   for(int k:{-1,1}){
    p.at(0,b,k);p.r(2,-19,2,3,eye);
    int q=-15+k*pulse+lift;
    p.poly(coat,{6,-18,16,q-10,12,q+1,8,q+5});
    p.line(7,-18,15,q-9,0xc0faff,2);
    p.jewel(8,-6+k*pulse,2,trim);p.star(13,-33-k*pulse,2,white);
   }
   p.at(0,b);p.jewel(0,-3,2,eye);return;
  }
  if(t==15){
   for(int k:{-1,1}){
    p.at(0,b,k);
    int q=-22+pulse*2;
    p.poly(0x762041,{5,-17,15,q,21,q+3,18,-8,14,-12,10,-7});
    p.line(6,-16,15,q,trim,2);p.line(15,q,20,q+3,0xe34837,2);
    p.line(14,q,13,-13,0xf56732);
   }
   p.at(0,b);p.line(-3,-10,-10,-1,coat,3);
   p.jewel(-13,-2,3,trim);
  }
  p.at(0,b);
  p.poly(coal,{-8,-19,-12,1,-5,-4,-2,2,3,-2,8,0,6,-19});
  p.poly(coat,{-8,-16,-10,-3,0,-8,3,-3,6,-16});
  p.line(-7,-15,1,-9,trim,2);p.line(0,-9,5,-14,trim);
  p.jewel(0,-12,2,eye);
  p.oval(0,-21,9,8,coat);
  p.oval(1,-20,7,6,night);
  for(int s:{-1,1}){
   p.at(1,b,s);p.line(2,-20,5,-22,eye,2);
   if(t==15){p.poly(amber,{6,-25,12,-34,11,-26,7,-22});p.line(8,-26,12,-33,shine);}
   p.r(7,-12-lift,5,4,trim);p.r(7,-13-lift,5,2,coat);
  }
  p.at(0,b);
  if(witch){
   p.poly(0x173a3d,{-15,-22,-10,-27,-8,-39,-3,-36,2,-41,5,-35,10,-28,14,-25,2,-24,-4,-22});
   p.poly(coat,{-12,-24,-8,-28,-7,-36,-2,-31,2,-39,6,-30,8,-28,-3,-26});
   p.line(-12,-23,3,-26,trim,2);p.line(3,-26,11,-26,trim);
   p.jewel(-4,-29,3,0xce6791);p.dot(-1,-17,0xa7e558);p.dot(3,-16,0xa7e558);
   p.line(11,-1,14,-26,bronze,3);p.line(11,-1,14,-26,amber);
   p.oval(14,-27,4,5,0x315844);p.oval(14,-27,3,3,eye);
   p.r(13,-29,2,2,white);embers(14,b-26,6,eye);
  }else if(reaper){
   p.poly(0x352951,{-10,-23,-7,-31,-12,-35,-2,-34,7,-30,10,-21,2,-26,-5,-22,-9,-17});
   p.line(-8,-20,1,-26,trim,2);p.line(2,-26,8,-23,trim);
   p.line(-9,-32,-3,-33,steel);p.r(-2,-17,6,1,steel);
   p.line(7,0,15,-30,0x5d497e,3);p.line(8,0,16,-30,steel);
   p.poly(0x9553d1,{14,-29,20,-33,25,-28,27,-17,23,-22,18,-25,13,-25});
   p.line(15,-29,20,-32,0xf0d5ff,2);p.line(20,-32,25,-27,silver);
   p.jewel(15,-27,2,0x4fe7e2);
  }else{
   p.poly(trim,{-7,-25,-9,-34,-5,-31,-2,-40-pulse,4,-28,6,-33,7,-25});
   p.poly(shine,{-4,-25,-2,-34,4,-25});
   p.oval(11,-14-lift,4,4,0xff782d);p.star(11,-14-lift,3,shine);
   embers(11,b-14,8,trim);
  }
 }
 void sentinel(){
  int b=-6-pulse-lift;
  // Detached slabs orbit a suspended core. The lids retract independently.
  for(int s:{-1,1}){
   p.at(0,b,s);
   p.poly(0x38415c,{6,-31,18,-51,24,-54,20,-44,27,-47,21,-30});
   p.line(13,-35,22,-52,0x68d8ff,3);p.line(22,-51,17,-35,white);
   p.poly(0x334263,{5,-19,20,-28,29,-15,14,-5,0,-9});
   p.poly(0x7187a0,{8,-19,20,-25,25,-15,13,-8,0,-11});
   p.line(4,-10,18,-15,0x98edff,2);p.jewel(13,-11,2,eye);
   p.at((32+lift)*s,b+3*pulse*s-3*lift,s);
   p.poly(0x253152,{-8,-27,4,-32,11,-27,13,-16,7,-7,-5,-6,-9,-13});
   p.poly(0x5b7697,{-7,-25,5,-30,10,-24,10,-17,-7,-16});
   p.line(-6,-26,4,-30,silver,2);p.r(-6,-17,18,3,0x2ca3cf);
   for(int i=-1;i<=1;i++){
    p.r(i*5,-15,4,7-abs(i),0x7794ab);p.r(i*5,-15,4,2,silver);
   }
   p.jewel(1,-22,4,0x1f3253);p.jewel(1,-22,3,eye);
   p.jewel(11,-33,2,0xb1fcff);
  }
  p.at(0,b);p.oval(0,-28,23,19,0x273459);p.oval(0,-30,21,15,0x7586ab);
  p.oval(0,-28,18,13,0x1e638b);p.oval(0,-28,16,11,night);
  p.oval(0,-28,cast?12:10,cast?10:8,eye);
  p.oval(cast?0:2,-28,cast?2:4,7,0x101934);p.oval(-3,-32,2,2,white);
  for(int s:{-1,1}){
   p.at(0,b,s);p.poly(0x5c6d8a,{1,-44,14,-44,23,-33,10,-36,0,-33-lift});
   p.line(3,-43,14,-43,silver,2);p.line(14,-43,20,-36,0xa5ccea,2);
   p.line(3,-33-lift,15,-36,0x9ff7ff);
   p.poly(0x596787,{2,-17,14,-20,17,-23,23,-21,16,-12,8,-8});
   p.line(5,-16,19,-21,silver);
  }
  p.at(0,b);p.jewel(0,-42,7,0x1c3c66);p.jewel(0,-42,5,eye);
  p.star(0,-42,3,white);p.jewel(0,-9,6,0x365f94);p.jewel(0,-9,4,eye);
  p.jewel(0,0,2,0xacffff);
 }
 void lord(){
  const bool king=t==11;
  int metal=king?0x562450:0x45435a,high=king?0xc96165:0x82819a,rim=king?0xffc65d:0xd29567;
  int b=-abs(step);
  for(int s:{-1,1}){
   p.at(0,b,s);
   p.poly(king?0x8b263d:0x492336,{7,-35,24,-36,32,-8+pulse,26,-12,28,-4,18,-8,11,-3,4,-24});
   p.poly(king?0xcf374e:0x823135,{15,-34,22,-33,27,-12,23,-18,22,-10,14,-16});
   p.line(21,-32,27,-11,high);
   if(king){
    int v=-49+pulse*s;
    p.poly(0xff7035,{12,-28,19,v,22,v+7,30,v-10,29,v+7,36,v-1,31,-28,24,-24});
    p.poly(0xffcd51,{18,-32,19,v+7,23,v+13,28,v-1,26,v+12,31,v+9,28,-28});
   }
   p.at(s*(11+step),s*step>0?-3:0,s);
   p.r(-6,-16,13,16,coal);p.r(-6,-13,15,8,metal);p.r(-5,-6,17,6,night);
   p.r(-4,-5,14,3,metal);p.line(-4,-5,7,-5,high);p.r(-6,-11,13,3,rim);
   p.r(-6,-12,12,1,shine);p.jewel(2,-11,2,eye);
  }
  p.at(0,b);
  p.r(-16,-34,32,22,night);
  p.poly(metal,{-18,-35,18,-35,15,-21,0,-16,-15,-21});
  for(int s:{-1,1}){
   p.at(0,b,s);
   p.line(1,-20,15,-26,high,3);p.line(1,-24,16,-31,rim,3);
   p.poly(high,{4,-34,13,-33,6,-29,2,-27});
   p.line(2,-18,14,-21,rim,2);
   p.poly(metal,{5,-17,15,-20,18,-9,7,-10});
   p.line(7,-11,16,-10,high,2);
   p.at(19*s,b,s);
   p.r(-3,-34,12,19,coal);
   p.oval(2,-34,11,9,night);p.oval(2,-35,10,7,metal);
   p.poly(high,{-7,-36,-3,-41,5,-42,10,-37,2,-39});
   p.line(-5,-39,3,-42,silver);p.line(-6,-30,11,-31,rim,2);
   for(int i:{1,7})p.poly(rim,{i-2,-39,i+4,-47,i+2,-38});
   p.r(-2,-25,12,6,metal);p.r(-2,-24,12,2,rim);
   p.oval(4,-16-lift,7,6,night);p.oval(4,-17-lift,6,5,metal);
   for(int j=0;j<3;j++)p.r(j*3,-19-lift,2,5,high);
  }
  p.at(0,b);p.jewel(0,-25,8,night);p.jewel(0,-25,6,bronze);p.jewel(0,-25,4,eye);p.star(0,-25,2,shine);
  p.poly(king?0x7b2038:0x37253a,{-6,-18,6,-18,6,-6,0,-2,-6,-6});
  p.line(0,-16,0,-5,rim);p.jewel(0,-13,3,amber);p.r(-14,-18,28,3,coal);
  p.oval(0,-43,15,13,night);p.oval(0,-45,14,11,metal);
  p.r(-12,-46,24,11,night);
  for(int s:{-1,1}){
   p.at(0,b,s);
   p.poly(high,{2,-49,9,-54,13,-50,14,-42,11,-45,2,-43});
   p.line(2,-44,12,-47,rim,2);
   p.line(3,-41,10,-43,eye,3);p.line(4,-41,8,-42,white);
   p.poly(metal,{9,-40,14,-45,13,-34,8,-31,4,-34});
   p.line(12,-39,10,-34,rim);
   if(king){
    p.poly(amber,{0,-50,6,-56,9,-52,16,-63,14,-48,2,-46});
    p.line(8,-49,15,-60,shine,2);p.jewel(10,-52,2,eye);
   }else{
    p.poly(bronze,{10,-51,17,-51,21,-60,22,-51,15,-43,12,-43});
    p.line(13,-51,17,-51,rim,2);p.line(17,-51,21,-59,shine);
   }
  }
  p.at(0,b);
  if(king){
   p.poly(amber,{-5,-51,0,-65,5,-51,0,-45});
   p.jewel(0,-53,4,0xb62a4d);p.jewel(0,-53,2,eye);
   p.line(-6,-38,0,-35,amber,2);p.line(6,-38,0,-35,amber,2);p.jewel(0,-35,2,eye);
   p.at(27,b-16-lift);
   p.line(-5,8,3,-6,bronze,4);p.line(-5,-10,11,-1,amber,4);
   p.poly(0x912744,{-1,-10,20,-44,23,-28,11,-6,6,-3});
   p.poly(0xff7d39,{2,-10,19,-41,20,-29,8,-6});
   p.line(3,-8,20,-42,shine,3);p.line(8,-7,21,-31,eye,2);
   p.jewel(3,-6,4,amber);p.jewel(3,-6,2,0xff3466);
   embers(-27,b-47,6,0xff984a);
  }else{
   p.r(-7,-39,14,7,high);for(int v=-5;v<7;v+=3)p.r(v,-38,2,6,night);
   p.line(0,-53,0,-44,rim,3);p.jewel(0,-49,3,bronze);
   for(int s:{-1,1}){
    p.at(24*s,b-15-lift,s);
    for(int n=0;n<6;n++){
     int u=n*4,v=int(5*sin(n*.7f))-lift*n*2;
     p.oval(u,v,3,2,night);p.oval(u,v,2,1,n%2?silver:steel);p.dot(u,v,night);
    }
    int v=-5-lift*10;
    for(int j=0;j<8;j++)p.line(22,v,22+int(12*cos(j*PI/4)),v+int(12*sin(j*PI/4)),steel,3);
    p.oval(22,v,9,9,night);p.oval(22,v,7,7,metal);p.oval(20,v-2,4,4,high);
    p.jewel(22,v,5,night);p.jewel(22,v,3,eye);
   }
  }
 }
 void dragon(){
  int b=-abs(step)-lift;
  for(int k:{-1,1}){
   p.at(0,b,k);
   int wing=-46+pulse*3-lift;
   p.poly(0x531d39,{11,-25,22,-43,39,wing-8,52,wing-4,59,-26,55,-31,53,-13,45,-23,39,-16,30,-21,22,-16});
   p.poly(0xb12d42,{16,-27,24,-40,39,wing-6,49,wing-2,54,-26,46,-32,51,-20,42,-26,37,-21,32,-27,26,-22});
   p.line(14,-27,25,-43,0xd24a36,4);p.line(25,-43,40,wing-8,0xff7b37,4);
   p.line(40,wing-8,51,wing-4,0xfc8c36,3);p.line(51,wing-4,57,-29,0xe84933,3);
   p.line(25,-42,41,wing-8,shine);p.line(41,wing-7,51,wing-4,amber);
   p.line(28,-39,39,-19,0xfa5531,2);p.line(33,wing-3,52,-15,0xff8e36,2);
   p.poly(shine,{35,wing-6,43,wing-13,41,wing-6});
   p.at(k*(16+step),k*step>0?-3:0,k);
   p.oval(0,-11,10,10,0x60213b);p.oval(2,-12,7,8,0xde4836);
   p.r(-6,-8,16,7,0x902537);p.r(-6,-7,14,2,0xff663c);
   for(int j=0;j<3;j++)p.poly(shine,{j*5-4,-5,j*5,-6,j*5-2,0});
  }
  p.at(0,b);p.oval(0,-24,19,18,0x771d39);p.oval(0,-22,14,16,0xee5c35);
  for(int j=0;j<5;j++){
   int a=11-j;int v=-26+j*4;
   p.line(-a,v,0,v+3,amber,4);p.line(0,v+3,a,v,amber,4);
   p.line(-a,v+1,0,v+4,bronze);p.line(0,v+4,a,v+1,bronze);
  }
  for(int k:{-1,1}){
   p.at(0,b,k);
   p.line(16,-30,25,-18-lift,night,12);
   p.line(16,-30,25,-18-lift,0xd73535,9);
   p.oval(23,-21-lift,6,6,0xf35532);
   for(int j=0;j<3;j++)p.poly(shine,{19+j*4,-20-lift,22+j*4,-21-lift,23+j*4,-12-lift});
   p.poly(0x9f2e41,{6,-39,18,-43,28,-45,22,-36,27,-31,17,-31,12,-27});
   p.line(13,-34,25,-43,0xff9b33,2);
   p.poly(bronze,{7,-42,12,-51,22,-53,24,-63+lift,28,-55,24,-46,16,-41});
   p.line(11,-50,22,-52,amber,4);p.line(22,-52,24,-62+lift,shine,3);p.line(18,-46,24,-50,0xf98531,3);
  }
  p.at(0,b);
  p.oval(0,-39,18,13,0xaa2a34);p.oval(0,-42,15,10,0xe3442c);
  p.poly(0xfe8130,{-9,-49,0,-60+lift,9,-49,0,-39});
  p.jewel(0,-51,4,0x912040);p.jewel(0,-51,2,eye);
  for(int s:{-1,1}){
   p.at(0,b,s);
   p.line(5,-39,14,-42,night,7);p.line(5,-39,12,-41,shine,3);
   p.r(9,-43,2,5,0x7d1931);
   p.line(3,-42,13,-46,amber,3);p.line(3,-43,13,-47,shine);
  }
  p.at(0,b);
  p.oval(0,-29,12,cast?8:5,0x441732);
  if(cast){p.oval(0,-27,9,5,0xff5b2a);p.star(0,-27,5,shine);}
  for(int k:{-9,-5,5,9})p.poly(white,{k-2,-32,k+2,-32,k,-26});
  p.oval(0,-35,10,4,0xf15127);p.r(-6,-37,3,3,night);p.r(4,-37,3,3,night);
  p.r(-5,-39,10,1,0xffb73e);
  for(int s:{-1,1})embers(s*32,b-29,9,0xff9634);
 }
 void draw(){
  switch(t){
   case 0:ooze();break;
   case 1:case 3:skirmisher();break;
   case 2:case 8:beast();break;
   case 4:case 5:case 16:sentry();break;
   case 6:dragon();break;
   case 9:sentinel();break;
   case 10:case 11:lord();break;
   case 12:case 13:case 14:case 15:spirit();break;
  }
 }
};
inline Texture2D atlas(){
 // Two eight-frame sequences per species. The dummy is drawn in the village.
 Image src=GenImageColor(128*16,80*17,BLANK);
 for(int t=0;t<17;t++)if(t!=7)for(int i=0;i<16;i++){
  Pixels p;Pose(p,t,i%8,i>=8).draw();p.blit(src,128*i,80*t,128,80,72);
 }
 Texture2D out=LoadTextureFromImage(src);UnloadImage(src);return out;
}
}
