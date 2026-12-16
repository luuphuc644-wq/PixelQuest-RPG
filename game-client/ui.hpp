#pragma once
#include <raylib.h>
#include <cmath>
#include <algorithm>
#include <fstream>
#include <filesystem>
#include <vector>
#ifdef __EMSCRIPTEN__
#include "web.hpp"
#else
#include "api.hpp"
#endif
Color col(unsigned v){return GetColor((v<<8)|255);}
constexpr int ink=0x152036,cream=0xfff0c6,gold=0xffc95a,mint=0x82e5b2,blue=0x263752;
void box(int x,int y,int w,int h,int c){DrawRectangle(x,y,w,h,col(c));}
#ifdef DrawTextEx
#undef DrawTextEx
#endif
Font uiFont{};
J translations;
string vi(const string& key){
 if(key.rfind("Requires level ",0)==0)return "Yêu cầu cấp "+key.substr(15);
 return translations.value(key,key);
}
void initVietnamese(){
 string dir=GetApplicationDirectory();
#ifdef __EMSCRIPTEN__
 dir="";
#endif
 std::ifstream lang(std::filesystem::u8path(dir+"vi.json"));
 lang>>translations;
 std::vector<int> letters;
 for(int i=32;i<384;i++)letters.push_back(i);
 for(int i=0x1ea0;i<=0x1ef9;i++)letters.push_back(i);
 for(int i:{416,417,431,432})letters.push_back(i);
 std::ifstream file(std::filesystem::u8path(dir+"BeVietnamPro-Medium.ttf"),std::ios::binary);
 std::vector<char> bytes((std::istreambuf_iterator<char>(file)),{});
 uiFont=LoadFontFromMemory(".ttf",(unsigned char*)bytes.data(),bytes.size(),40,letters.data(),letters.size());
 SetTextureFilter(uiFont.texture,TEXTURE_FILTER_BILINEAR);
}
int widthOf(const string& s,int size){return int(MeasureTextEx(uiFont,s.c_str(),size,0).x);}
void txt(string s,int x,int y,int size=20,int c=cream){DrawTextEx(uiFont,s.c_str(),{float(x),float(y)},size,0,col(c));}
void center(string s,int x,int y,int size=20,int c=cream){txt(s,x-widthOf(s,size)/2,y,size,c);}
// 9-pixel silhouettes shared by the HUD, menus and card illustrations.
enum Glyph { Person,Lock,Mail,Eye,Play,Pack,Chart,Book,Gem,Stack,SoundMark,
             Coin,Bolt,Feather,Heart,Blade,Shield,Flame,Boot,Cross,Plus,Back,MapPin,Star,Door,BowMark,StaffMark,TwinMark,HammerMark };
void glyph(int id,int x,int y,int c=gold,int s=2){
 static const int rows[][9]={
  {56,124,124,124,56,0,254,511,511}, {56,68,68,254,254,238,238,254,254},
  {0,511,387,325,297,273,257,511,0}, {0,56,198,273,313,273,198,56,0},
  {64,96,112,120,124,120,112,96,64}, {56,40,254,238,130,254,146,146,254},
  {4,76,315,297,297,297,489,204,128}, {0,198,313,257,325,257,325,257,238},
  {16,56,124,238,455,238,124,56,16}, {60,66,322,378,322,322,382,256,252},
  {8,26,57,249,249,249,57,26,8}, {124,198,315,365,365,365,315,198,124},
  {12,24,56,112,254,28,56,48,96}, {7,31,61,122,116,232,208,224,256},
  {0,198,495,511,511,254,124,56,16}, {7,15,30,60,248,112,232,388,256},
  {16,124,511,479,387,238,124,56,16}, {8,28,58,126,247,239,199,238,124},
  {30,62,30,60,124,252,230,511,254}, {0,130,68,40,16,40,68,130,0},
  {0,16,16,16,254,16,16,16,0}, {0,32,64,128,511,128,64,32,0},
  {56,124,238,198,238,124,56,16,16}, {16,16,56,56,511,56,56,16,16},
  {248,136,132,130,159,130,132,136,248},
  {192,176,136,134,511,134,136,176,192},
  {4,14,47,26,60,96,192,384,256},
  {257,387,455,238,124,56,254,198,257},
  {248,248,50,62,50,48,48,48,48}
 };
 x-=s*9/2;y-=s*9/2;
 for(int i=0;i<9;i++)for(int j=0;j<9;j++)if(rows[id][i]&(256>>j)){
  int u=x+s*j,v=y+s*i;
  box(u,v+s/2,s,s,0x140f27);box(u,v,s,s,c);
  if(i<4)DrawRectangle(u,v,s,s,Fade(WHITE,.33f-.08f*i));
 }
}
void tile(int x,int y,int w,int h,int c,int cut=5){
 box(x+cut,y,w-cut*2,h,c);box(x,y+cut,w,h-cut*2,c);box(x+2,y+2,w-4,h-4,c);
}
void panel(int x,int y,int w,int h){
 bool big=w>420&&h>220;
 tile(x+1,y+4,w,h,0x0e0c20);
 tile(x,y,w,h,big?0xeab673:0x667293);
 tile(x+2,y+2,w-4,h-4,0x141329);
 DrawRectangleGradientV(x+5,y+5,w-10,h-10,col(big?0x30294c:0x282842),col(0x15162d));
 box(x+9,y+3,w-18,1,big?0x98604a:0x3f4264);
 if(big){
  for(int a:{x+8,x+w-8})for(int b:{y+8,y+h-8}){
   DrawPoly({float(a),float(b)},4,9,0,col(0x644454));
   DrawPoly({float(a),float(b)},4,6,0,col(gold));box(a-2,b-2,4,4,cream);
  }
 }
}
bool hover(int x,int y,int w,int h){return CheckCollisionPointRec(GetMousePosition(),{float(x),float(y),float(w),float(h)});}
bool blocked=false;
bool button(string label,int x,int y,int w,int h=40,bool selected=false,int icon=-1){
 bool over=!blocked&&hover(x,y,w,h);
 int size=h>=48?21:18;
 while(size>12&&widthOf(label,size)>w-(icon>=0?60:12))--size;
 y+=over?(IsMouseButtonDown(0)?2:-2):0;
 int rim=over?cream:selected?0xffe499:0x68678e;
 tile(x,y+3,w,h,selected?0x904528:0x111128);
 tile(x,y,w,h,rim);tile(x+2,y+2,w-4,h-4,selected?0xffb94d:over?0x515182:0x343457);
 DrawRectangleGradientV(x+4,y+3,w-8,h-6,col(selected?(over?0xffec95:0xffda77):over?0x5f5a88:0x414267),
                        col(selected?0xf59b42:over?0x41395f:0x292947));
 if(selected||over){
  int u=x+5+int((w-32)*(.5+.5*sin(GetTime()*2.1)));
  box(u,y+2,22,2,cream);
 }
 int c=selected?0x392038:over?cream:0xe6e3ff;
 if(icon>=0)glyph(icon,x+23,y+h/2,c);
 center(label,x+w/2+(icon>=0?7:0),y+(h-size)/2-1,size,c);
 return over&&IsMouseButtonPressed(0);
}
int num(const J& j,string k){return j.at(k).get<int>();}
string str(const J& j,string k){return j.at(k).get<string>();}
bool key(int k){return IsKeyPressed(k);}
void bar(int x,int y,int w,int v,int max,int c){
 int length=(w-2)*std::clamp(v,0,max)/max;
 box(x,y,w,10,0x0c0b20);box(x+1,y+1,length,8,c);
 DrawRectangle(x+1,y+1,length,2,Fade(WHITE,.38f));
 if(length>2)box(x+length-1,y+2,2,6,cream);
}
unsigned scatter(int x,int y){
 unsigned h=x*2654435761u ^ y*2246822519u;
 h^=h>>16;h*=0x7feb352du;return h^(h>>15);
}
void tree(int x,int y,int s=1){
 unsigned k=scatter(x,y);
 int variant=k%4;
 const int palettes[][5]={{0x10363c,0x175044,0x216c4c,0x439857,0x81bc57},
 {0x18363c,0x194648,0x225854,0x307d66,0x57a66d},
 {0x203938,0x2a5844,0x408245,0x70aa4d,0xaece58},
 {0x173738,0x255544,0x2a7249,0x499256,0x77b450}};
 auto palette=palettes[variant];
 auto r=[&](int a,int b,int w,int h,int c){box(x+a*s,y+b*s,w*s,h*s,c);};
 DrawEllipse(x+4,y,34*s,9*s,Fade(col(0x122b31),.4f));
 r(-10,-40,20,40,0x322430);r(-7,-28,13,26,0x633c31);r(-7,-26,4,23,0x9e6237);
 for(int i:{-1,1})for(int j=0;j<4;j++)r(i*(7+3*j)-3,-12+3*j,8,6,j==3?0x4a3130:0x633c31);
 int peak=-64-int(k%25);
 for(int layer=0;layer<3;layer++){
  int width=layer==0?35:layer==1?30:20;
  int b=layer==0?-32:layer==1?-50:peak;
  if(variant==1&&layer==2)width=15;
  for(int i=-width;i<width;i+=5){
   int mid=b+abs(i)*abs(i)/(width*2)+int(scatter(i+layer,x+y)%8);
   r(i,mid-13,6,22,palette[0]);r(i,mid-16,6,19,palette[1]);
   r(i,mid-18,6,14,palette[2]);r(i,mid-18,6,7,palette[3]);
   if(i<3&&(i+layer)%3)r(i,mid-19,6,4,palette[4]);
   if((i+layer)%4==0)r(i,mid-1,5,6,palette[2]);
  }
 }
 if(variant==2)for(int i=0;i<6;i++)r(-25+i*9,-38-i*19%28,5,5,i%2?0xf28642:0xffc061);
}
// Local coordinates use the feet as anchor. The head, cloth, hands and feet
// have independent poses so the contact foot stays planted between steps.
void adventurer(int x,int y,int step,int face,int unit,int role,int armor,int held,int phase,int glow,int frame,bool lean,bool blink){
 int s=std::max(1,(unit*2+1)/3);
 int coat[]={0x217761,0x546190,0x603da5,0x483364};
 int trim[]={0x8bd96d,0xb7e6fb,0xc78fff,0xf6668c};
 int scarf[]={0xf28b37,0xe34151,0x5ee7fa,0xdb3859};
 int c=coat[role],bright=trim[role],accent=scarf[role],dark=0x17132b;
 int bob=frame==1?1:frame==3?-1:0;
 int rise=abs(step)/3+(frame==1&&!lean?1:0);
 int tilt=lean?3:phase==2?2:phase==1?-1:0;
 auto r=[&](int a,int b,int w,int h,int color){
  box(x+(face==1?a:-a-w)*s,y+b*s,w*s,h*s,color);
 };
 int swing=step/2;
 DrawEllipse(x,y,7*s,2*s,Fade(BLACK,.31f));
 for(int k:{-1,1}){
  int a=3*k+swing*k-(lean?2:0),b=(k*step<0?-abs(step)/2:0);
  r(a-2,b-6,4,6,dark);r(a-1,b-5,2,2,0x554263);
  r(a-2,b-3,5,3,dark);r(a-1,b-3,3,2,0x954e36);r(a,b-3,2,1,0xe69b4a);
 }
 y-=rise*s;
 int tail=lean||step?3:0;
 for(int i=0;i<7;i++){
  int a=-5-i/2-i*tail/4,b=-11+i+(i>3?bob:0);
  r(a-1,b,8,3,dark);r(a,b,6,2,c);
  r(a,b,1,2,i%3?bright:accent);
 }
 r(-5,-12,10,9,dark);r(-4,-10,8,6,c);
 r(-3,-10,2,5,bright);r(-4,-6,8,2,0x703738);r(0,-6,2,2,gold);
 if(armor){
  r(-4,-11,8,5,0x303457);r(-4,-10,7,2,armor);r(-2,-8,4,2,armor);
  r(-2,-10,2,1,cream);r(0,-9,1,2,cream);
 }
 int arm=-6-swing/2+tilt/2,elbow=-10+step/3;
 r(arm-1,elbow-1,5,6,dark);r(arm,elbow,3,3,armor?armor:bright);
 r(arm,elbow,2,1,cream);r(arm,elbow+3,3,1,0xf4ac65);
 r(4,-10-phase,3+phase,3,dark);r(4,-9-phase,3+phase,1,bright);
 // Scarf drifting behind the head.
 r(-5,-13,11,3,dark);r(-5,-12,10,2,accent);r(-2,-12,5,1,cream);
 for(int i=0;i<4+tail;i++)r(-6-i,-12+(i>1?bob:0)+i/3,2,2,accent);
 int origin=x;x+=tilt*s;
 r(-6,-20,13,8,dark);r(-5,-21,10,10,dark);
 r(-5,-19,11,6,0xd57550);r(-2,-18,8,5,0xffcd89);
 r(-4,-17,2,2,0xffb975);r(-2,-14,2,1,0xf19165);
 for(int a:{0,4}){
  r(a,-17,1,blink?1:3,dark);if(!blink)r(a,-17,1,1,cream);
 }
 r(-6,-20,5,4,0x713d39);r(-5,-17,2,4,0x874635);
 r(-2,-19,2,3,0xab5937);r(0,-19,3,1,0xc26b3e);
 r(-7,-21,14,4,dark);r(-5,-23,10,3,dark);
 r(-6,-20,12,2,c);r(-5,-21,10,2,bright);r(-4,-22,8,2,c);
 r(-4,-21,3,1,bright);
 if(role==0){
  r(-7,-19,3,6,dark);r(-6,-19,2,5,c);r(-6,-17,1,3,bright);
  r(-4,-20,11,1,bright);r(-5,-20,2,2,gold);
  for(int i=0;i<5;i++)r(-6-i,-21-i+bob*i/4,2,2,i<2?accent:gold);
 }else if(role==1){
  r(-6,-19,13,2,0x9fb9e0);r(-6,-17,3,5,c);r(-5,-17,1,4,bright);
  r(1,-21,2,5,gold);r(1,-21,1,3,cream);
  r(-5,-25,7,3,dark);r(-7,-24,6,2,dark);
  r(-5,-24,6,2,accent);r(-8,-23+bob,4,2,accent);r(-5,-24,4,1,0xff9465);
 }else if(role==2){
  for(int i=0;i<5;i++){r(-5-i,-22-i,10-2*i,2,dark);r(-4-i,-22-i,8-2*i,1,c);}
  r(-9,-20,18,3,dark);r(-8,-19,16,1,bright);r(-5,-21,11,1,gold);
  r(1,-22,3,3,accent);r(2,-22,1,2,cream);r(-9,-26+bob,2,2,gold);
 }else{
  r(-7,-19,3,7,c);r(-3,-15,10,3,dark);r(-3,-14,8,1,0x544274);
  r(-6,-19,12,1,bright);r(-5,-21,4,1,bright);
  r(-8,-23,3,4,accent);r(-10,-22+bob,3,2,accent);
 }
 x=origin;
 if(held<0)held=role==2?14:role==3?15:role==1?13:3;
 int scale=s,u=x+face*(7+phase)*scale,v=y-(8+phase+bob)*scale;
 auto dot=[&](int i,int j,int c){box(u+i*scale*face,v+j*scale,scale,scale,c);};
 int shine=glow?glow:cream;
 if(held==3||held==6){
  for(int j=-4;j<=4;j++){
   dot(-1,j,0xeedfb6);
   dot(2-abs(j)/2,j,held==6?0x72d9ff:0xc78342);
  }
  for(int j:{-4,4})dot(-1,j,gold);
 }else if(held==14){
  for(int j=-5;j<=3;j++)dot(0,j,0xa15c3b);
  for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)if(abs(i)+abs(j)<=1)dot(i,j-5,0x7fe9ff);
  dot(0,-5,0xffffff);dot(0,-3,gold);
 }else if(held){
  bool twin=held==15||held==50003;
  if(held==50005||held==50009)for(int j=-1;j<=1;j++)dot(j,-4,shine);
  if(held==50007||held==50011)for(int k:{-1,1}){dot(k,-2,shine);dot(k*2,-1,gold);}
  int reach=twin?4:held>=50001?8:7;
  for(int k=0;k<=(int)twin;k++){
   int ofs=k?-13:0;
   for(int i=-1;i<=1;i++)dot(i+ofs,-1,gold);
   for(int j=2;j<=reach;j++){
    int bend=phase?(j-1)*phase/2:0;
    int rise=phase==2?-1: -j;
    dot(ofs+bend,rise,shine);
    if(!twin&&j<reach)dot(ofs+bend-1,rise+int(phase==2),0x729fc5);
   }
   dot(ofs,0,0xffcc8c);
  }
 }
 dot(0,0,0xffc48e);
}

void actor(int x,int y,int type,int step=0,int face=1,int scale=3,int role=0,int armor=0,int held=-1,int phase=0,int glow=0,int frame=0,bool lean=false,bool blink=false){
 if(!type){adventurer(x,y,step,face,scale,role,armor,held,phase,glow,frame,lean,blink);return;}
 static const char* sprites[][17]={
 {"    ggggg   ","   gGGGGgg  ","  gGGGGGGg  ","  ggkkkkgg  "," ggksSSSSk  ","  gkskSSkk  ","  gkSSSSSk  ","   rrrrrr  b"," rrggbbgk b ","  skggGgks b","   bbybbk  b","   gggggk b ","   kk  kk   ","   bb  bb   ",nullptr},
 {"     yy     ","    yRRy    ","   RRRRRR   ","  RRRRRRRR  ","  RkkkkkkR  ","  RkSSSSkR  ","  RkskSkkR  ","   wwwwkw   ","  RRryrRRR  ","  SRrrrRRS  ","   rryrrr   ","   RRRRRR   ","   kk  kk   ","   bb  bb   ",nullptr},
 {"    gggg    ","  ggGGGGgg  "," gGwGGGGGGg "," gGGGGGGGGg ","gGGkGGGGkGGg","gGGkGGGGkGGg","gGGGGkkGGGGg"," gggggggggg ",nullptr},
 {"  bbbbbbbb  "," bbbbyybbbb ","GggggggggggG"," GgkkkkkkgG ","  ggRggRgg  ","  gggggggg  ","   gwwwwg   ","  bbbyybbb  "," gbbrbrbbbg "," ggbrbrbbgg ","   kk  kk   ","   bb  bb   ",nullptr},
 {" a        a "," aa      aa "," aaaaaaa aa "," aAaAAAAaAA "," aaAAAAAAAa "," aakAAAAkaa "," aayAAAayaa ","  aaawwaaa  ","  AwwkkwwA  ","   AwwwwA   ","   aa  aa   ","   kk  kk   ",nullptr}};
 static string codes="kbgGsSryRwAa";
 static int colors[]={0x161e32,0x884831,0x22644e,0x80d952,0xe19362,0xffd29b,0xa53540,gold,0xf46749,cream,0x97aec4,0x495679};
 int n=0;while(sprites[type][n])n++;
 DrawEllipse(x,y,6*scale,2*scale,Fade(BLACK,.28f));
 for(int pass=0;pass<2;pass++)for(int i=0;i<n;i++)for(int j=0;j<12;j++){
  auto k=codes.find(sprites[type][i][j]);if(k==string::npos)continue;
  int d=pass?0:1;
  int hue=colors[k];
  box(x+((face>0?j:11-j)-6)*scale-d,y+(i-n)*scale-d-(i==n-1?(j<6?step:-step):abs(step)),scale+2*d,scale+2*d,pass?hue:ink);
 }
}
