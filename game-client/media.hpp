#pragma once
#include "ui.hpp"
#include <array>
enum Motion {Idle,Walk,Run,Attack,Cast,Dodge,Hurt,Death,Talk,Drink,MotionCount};
#include "heroes.hpp"
#include "bestiary.hpp"
struct Media{
 Texture2D sheet{},foes{};
 Sound tones[20]{};
 float volume=.45f;
 bool music=true,audio=false;
 int beat=0;
 double next=0;
 int armor=0,held=-1,glow=0;
 void bake(int tint){
  armor=tint;
  Image src=GenImageColor(80*8,60*MotionCount*4,BLANK);
  for(int role=0;role<4;role++)for(int mode=0;mode<MotionCount;mode++)for(int f=0;f<8;f++){
   Pixels p;
   heroPose(p,role,Motion(mode),f,armor,glow);
   p.blit(src,80*f,60*(role*MotionCount+mode),80,60,50);
  }
  if(sheet.id)UnloadTexture(sheet);
  sheet=LoadTextureFromImage(src);UnloadImage(src);
 }
 void init(){
  bake(0);foes=Bestiary::atlas();
  InitAudioDevice();audio=IsAudioDeviceReady();
  if(!audio)return;
  SetMasterVolume(volume);
  const float hz[]={620,320,880,134,988,740,261.63,293.66,329.63,392,440,493.88,523.25,659.25,167,111,525,122,840,380};
  for(int i=0;i<20;i++){
   int count=i>=14?(i==15?11900:i==14?2900:4600):i<6?6400:15876;
   unsigned noise=56173;
   std::vector<short> pcm(count);
   for(int j=0;j<count;j++){
    float t=j/22050.f,k=1.f-j/float(count),phase=2*PI*hz[i]*t;
    if(i<6)phase*=1+(i==3?-.8f:.42f)*t;
    float sample=sin(phase)+.28f*sin(2*phase)+.14f*sin(3*phase);
    if(i>=14){
     noise=noise*1664525u+1013904223u;
     float air=(int(noise>>16)-32768)/32768.f;
     float fall=(1+k)*phase*.66f;
     if(i==14||i==15)sample=.75f*sinf(fall)+air*(i==14?.55f:.32f)+.27f*sinf(phase*2.01f);
     if(i==16)sample=.58f*air+.37f*sinf(fall*3);
     if(i==17||i==19)sample=.56f*air+sinf(fall)*.52f+.24f*sinf(fall*1.7f);
     if(i==18)sample=.66f*sinf(phase*(1+t*1.3f))+.34f*sinf(phase*1.5f);
    }
    pcm[j]=short(8500*std::min(1.f,t*140)*k*k*sample);
   }
   Wave w{(unsigned)count,22050,16,1,pcm.data()};
   tones[i]=LoadSoundFromWave(w);
   SetSoundVolume(tones[i],i<6?.88f:i>=14?.58f:.28f);
  }
 }
 void play(int i){if(audio)PlaySound(tones[i]);}
 void update(int zone){
  if(audio&&music&&GetTime()>next){
   static const int melody[]={0,2,3,5,4,2,1,3,0,2,4,6,7,4,3,1};
   play(6+melody[(beat++ + zone*3)%16]);next=GetTime()+(zone>1?.31:.43);
  }
 }
 void draw(int role,Motion m,double elapsed,int x,int y,int face,float scale=1,Color hue=WHITE,bool shadow=true){
  static const float times[]={.21f,.095f,.062f,.033f,.062f,.026f,.032f,.07f,.105f,.065f};
  int f=int(std::max(0.,elapsed)/times[m]);
  if(m==Idle)f=int(elapsed*12)%48==47?7:f%7;
  else f=(m<=Run||m==Talk)?f%8:std::min(7,f);
  Rectangle src={float(f*80),float((role*MotionCount+m)*60),float(80*face),60};
  float u=2*scale;
  if(shadow)DrawEllipse(x,y+1,14*u,3*u,Fade(col(0x130e28),.38f));
  if(m==Dodge)for(int i=3;i>0;i--)
   DrawTexturePro(sheet,src,{float(x-i*face*14),float(y),80*u,60*u},{40*u,50*u},face*12.f,Fade(SKYBLUE,.55f-i*.12f));
  float angle=m==Death?-face*f*11.f:m==Dodge?face*(18.f-f*2):m==Hurt?-face*(7-f)*2.5f:0.f;
  DrawTexturePro(sheet,src,{float(x),float(y),80*u,60*u},{40*u,50*u},angle,m==Hurt&&f%2==0?PINK:hue);
 }
 void monster(float x,float y,int type,int face,double seconds,float prep,float recoil,bool angry,bool slowed=false,float hit=0,float zoom=1){
  if(type<0||type>16||type==7)return;
  bool boss=bossType(type),cast=prep>0||recoil>0;
  int hue=slowed?0x79e8ff:angry?0xff572c:monsterHue(type);
  float u=(boss?2.35f:2.f)*zoom;
  float size=(boss?26:12)*u;
  DrawEllipse(x,y,size,size*.26f,Fade(col(0x151626),.42f));
  float power=std::max(prep,recoil);
  if(boss||cast||slowed){
   DrawEllipseLines(x,y,size+6,size*.34f,Fade(col(hue),.61f));
   DrawCircleGradient(x,y-size*.74f,size*1.75f,Fade(col(hue),.15f+.3f*power),BLANK);
   for(int i=0;i<(boss?11:5);i++){
    float a=i*2.399f+float(seconds),k=fmodf(seconds*1.3f+i*.16f,1.f);
    DrawRectangle(x+cosf(a)*size,y+sinf(a)*size*.28f-k*size,3,4,Fade(col(hue),1-k));
   }
  }
  int f=cast?8+std::clamp(int(7.99f*(prep>0?prep:recoil)),0,7):int(seconds*(angry?13:9))%8;
  float slide=face*((boss?23:14)*recoil-6*prep-4*hit);
  Rectangle src{128.f*f,80.f*type,128.f*face,80};
  Rectangle dst{x+slide,y,128*u,80*u};
  float angle=face*(8*recoil-4*prep-6*hit);
  DrawTexturePro(foes,src,dst,{64*u,72*u},angle,slowed?Color{163,223,255,255}:WHITE);
  if(hit>0||power>.45f){
   BeginBlendMode(BLEND_ADDITIVE);
   DrawTexturePro(foes,src,dst,{64*u,72*u},angle,Fade(hit>0?WHITE:col(hue),hit>0?.9f*hit:power*.36f));
   EndBlendMode();
  }
 }
 void close(){
  UnloadTexture(sheet);UnloadTexture(foes);
  if(audio){for(auto& t:tones)UnloadSound(t);CloseAudioDevice();}
 }
};
