#pragma once
#include "ui.hpp"
#include <array>
enum Motion {Idle,Walk,Run,Attack,Cast,Dodge,Hurt,Death,Talk,Drink,MotionCount};
struct Media{
 RenderTexture2D sheet{};
 Sound tones[14]{};
 float volume=.45f;
 bool music=true,audio=false;
 int beat=0;
 double next=0;
 // 4 roles x 10 actions, four 72x72 pixel frames per row.
 int armor=0,held=-1,glow=0;
 void bake(int tint){
  armor=tint;

  BeginTextureMode(sheet);ClearBackground(BLANK);
  for(int role=0;role<4;role++)for(int mode=0;mode<MotionCount;mode++)for(int f=0;f<4;f++){
   int a=f*72+35,b=(role*MotionCount+mode)*72+58;
   int swing=f==1?1:f==3?-1:0;
   if(mode==Attack){a+=f==0?-4:f==2?4:0;b+=f==2?3:0;}
   if(mode==Dodge){a+=swing*4;b+=4;}
   if(mode==Hurt)a-=6-f*2;
   if(mode==Death)b+=f*4;
   if(mode==Talk)b-=abs(swing);
   if(mode==Cast)b-=f==2?4:f==1?2:0;
   actor(a,b,0,mode==Walk?swing*3:mode==Run?swing*6:0,1,3,role,armor,held,(mode==Attack||mode==Cast)?(f==2?2:f==1?1:0):0,glow,f,mode==Run||mode==Dodge,mode==Hurt||(mode==Idle&&f==3));
   if(mode==Cast){
    int tint[]={mint,0xffb363,0xd098ff,0xff7394};
    glyph(Star,a+20,b-25,tint[role],f==1?2:1);
   }
   if(mode==Dodge)for(int i=0;i<3;i++)box(a-25,b-12-i*9,7+f*3,2,mint);
   if(mode==Drink){box(a+11,b-12-f*5,8,9,0xe84859);box(a+13,b-15-f*5,4,3,cream);}
   if(mode==Talk)for(int i=0;i<=f;i++)box(a-8+i*5,b-53,3,3,cream);
  }
  EndTextureMode();
 }
 void init(){
  sheet=LoadRenderTexture(288,72*MotionCount*4);
  bake(0);
  InitAudioDevice();audio=IsAudioDeviceReady();
  if(!audio)return;
  SetMasterVolume(volume);
  const float hz[]={620,320,880,134,988,740,261.63,293.66,329.63,392,440,493.88,523.25,659.25};
  for(int i=0;i<14;i++){
   int count=i<6?6400:15876;
   std::vector<short> pcm(count);
   for(int j=0;j<count;j++){
    float t=j/22050.f,k=1.f-j/float(count),phase=2*PI*hz[i]*t;
    if(i<6)phase*=1+(i==3?-.8f:.42f)*t;
    pcm[j]=short(8500*std::min(1.f,t*100)*k*k*(sin(phase)+.28f*sin(2*phase)+.14f*sin(3*phase)));
   }
   Wave w{(unsigned)count,22050,16,1,pcm.data()};
   tones[i]=LoadSoundFromWave(w);
   SetSoundVolume(tones[i],i<6?.88f:.28f);
  }
 }
 void play(int i){if(audio)PlaySound(tones[i]);}
 void update(int zone){
  if(audio&&music&&GetTime()>next){
   static const int melody[]={0,2,3,5,4,2,1,3,0,2,4,6,7,4,3,1};
   play(6+melody[(beat++ + zone*3)%16]);next=GetTime()+(zone>1?.31:.43);
  }
 }
 void draw(int role,Motion m,double elapsed,int x,int y,int face,int scale=1){
  static const float times[]={.28f,.13f,.085f,.065f,.09f,.05f,.06f,.12f,.19f,.1f};
  int f=int(elapsed/times[m]);
  if(m==Idle){
   // Short blink every few breaths.
   int beat=int(elapsed*12)%48;
   f=beat==47?3:(beat%16<5?0:beat%16<12?1:2);
  }else f=(m<=Run||m==Talk)?f%4:std::min(3,f);
  Rectangle src={float(f*72),float(sheet.texture.height-(role*MotionCount+m+1)*72),float(72*face),-72};
  if(m==Dodge)for(int i=3;i>0;i--)
   DrawTexturePro(sheet.texture,src,{float(x-i*face*10),float(y),72.f,72.f},{36,58},face*12.f,Fade(SKYBLUE,.5f-i*.11f));
  DrawTexturePro(sheet.texture,src,{float(x),float(y),72.f*scale,72.f*scale},{36.f*scale,58.f*scale},m==Death?f*26.f:m==Dodge?face*(16.f-f*3):m==Hurt?-face*(3-f)*6.f:0.f,m==Hurt&&f%2==0?PINK:WHITE);
 }
 void close(){
  UnloadRenderTexture(sheet);
  if(audio){for(auto& t:tones)UnloadSound(t);CloseAudioDevice();}
 }
};
void monster(int x,int y,int type,int step,bool angry){
 if(type<3){actor(x,y,type+2,step);return;}
 if(type>=7){
  static const int colors[]={0x88ef68,0x8ceaff,0xb8a3ff,0xff963d,0xf54c7d};
  int c=angry?0xff503a:colors[type-7];
  DrawEllipseLines(x,y,52,17,col(c));
  actor(x,y,type==7?2:type==8?4:3,step,1,6);
  int top=y-(type==7?48:72)+step;
  for(int i=-1;i<=1;i++)box(x+i*14-5,top-12+abs(i)*4,10,16,c);
  box(x-21,top,42,6,gold);
  if(type==9){box(x-17,y-47,34,19,ink);box(x-5,y-45,10,15,c);}
  if(type>=10)for(int a:{-1,1}){
   box(x+a*30-7,y-42,14,31,c);
   if(type==11)DrawTriangle({float(x+a*24),float(y-18)},{float(x+a*24),float(y-46)},{float(x+a*65),float(y-78)},col(c));
  }
  return;
 }
 if(type==6){
  for(int s:{-1,1})for(int i=0;i<6;i++){
   int a=x+s*(18+i*6),b=y-51-i*4+step*i;
   box(a,b,7,42-i*4,ink);box(a+1,b+4,5,34-i*4,angry?0xf98b39:0xb64251);
  }
  actor(x,y,4,step,1,5);
  for(int s:{-1,1}){box(x+s*17-4,y-46,9,6,angry?gold:0xfc3737);box(x+s*22-3,y-66,7,15,gold);}
  return;
 }
 actor(x,y,3,step,1,type==4?4:3);
 int c=type==3?cream:type==4?0x89a53b:0x44375c;
 box(x-12,y-36,24,16,c);box(x-9,y-31,18,5,ink);box(x-6,y-30,3,3,0xff6347);box(x+4,y-30,3,3,0xff6347);
 if(type==5){box(x-4,y-46,8,11,0xd54452);box(x-14,y-22,28,16,c);}
}
