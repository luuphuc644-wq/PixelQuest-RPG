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
void panel(int x,int y,int w,int h){
 box(x+4,y+6,w,h,0x101c29);box(x,y,w,h,ink);box(x+3,y+3,w-6,h-6,0x708494);
 box(x+5,y+5,w-10,h-10,blue);box(x+9,y+9,w-18,h-18,ink);
 for(int a:{x+4,x+w-9})for(int b:{y+4,y+h-9})box(a,b,5,5,gold);
}
bool hover(int x,int y,int w,int h){return CheckCollisionPointRec(GetMousePosition(),{float(x),float(y),float(w),float(h)});}
bool blocked=false;
bool button(string label,int x,int y,int w,int h=40,bool selected=false){
 bool over=!blocked&&hover(x,y,w,h);
 int c=over?cream:selected?gold:0x425777;
 box(x,y+3,w,h,0x0e1627);box(x,y,w,h,c);box(x+2,y+2,w-4,h-4,over?0xeab55b:selected?0x73483c:blue);
 int size=18;while(size>12&&widthOf(label,size)>w-10)--size;
 center(label,x+w/2,y+(h-size)/2,size,over?ink:cream);
 return over&&IsMouseButtonPressed(0);
}
int num(const J& j,string k){return j.at(k).get<int>();}
string str(const J& j,string k){return j.at(k).get<string>();}
bool key(int k){return IsKeyPressed(k);}
void bar(int x,int y,int w,int v,int max,int c){
 box(x,y,w,10,0x101827);box(x+1,y+1,(w-2)*std::clamp(v,0,max)/max,8,c);
}
void tree(int x,int y,int s=1){
 auto r=[&](int a,int b,int w,int h,int c){box(x+a*s,y+b*s,w*s,h*s,c);};
 r(-28,-6,56,10,0x285343);r(-9,-39,18,39,0x4e3631);r(-5,-32,5,29,0xad6940);
 for(int i=0;i<3;i++){
  int w=36-i*6,b=-24-21*i;
  r(-w,b-20,w*2,24,0x173d3c);r(-w+6,b-29,w*2-12,26,0x22604b);
  r(-w+11,b-32,w*2-22,21,0x398457);r(-w+11,b-30,10,13,0x64ae60);
  r(2,b-19,9,6,0x499c55);
 }
 r(-9,-105,18,14,0x83bf61);
}
void actor(int x,int y,int type,int step=0,int face=1,int scale=3,int role=0,int armor=0){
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
  if(!type&&role&&j>=10&&i>=7)continue;
  int d=pass?0:1;
  int hue=colors[k];
  if(!type&&role&&(k==2||k==3)){
   int palette[4][2]={{0,0},{0x526886,0xb6d9ef},{0x6341ac,0xc796fc},{0x4a2549,0xe96285}};
   hue=palette[role][k-2];
  }
  if(!type&&armor&&i>=8&&i<=11){
   static const char* plate[]={" hhmhhmhmm  ","   smhmms   ","   smymms   ","   mmsmms   "};
   char p=plate[i-8][j];
   if(p=='h')hue=armor;
   if(p=='m')hue=(armor&0xfefefe)>>1;
   if(p=='s')hue=0x26324a;
   if(p=='y')hue=gold;
  }
  box(x+((face>0?j:11-j)-6)*scale-d,y+(i-n)*scale-d-(i==n-1?(j<6?step:-step):abs(step)),scale+2*d,scale+2*d,pass?hue:ink);
 }
 if(!type&&role){
  int a=x+face*5*scale;
  box(a,y-8*scale,scale,6*scale,role==2?0x8d6137:0xdedff0);
  if(role==2)box(a-scale,y-10*scale,3*scale,3*scale,0x8cf4ff);
  else box(a-scale,y-5*scale,3*scale,scale,gold);
 }
}
