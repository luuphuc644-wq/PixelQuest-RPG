#pragma once
#include <array>
// Rasterize at native pixel resolution once, then draw whole animation frames.
// Every figure is anchored at the soles. Local y coordinates point downward.
struct Pixels {
 static constexpr int W=128,H=80,base=72;
 int data[H][W]{};
 int x=0,y=0,dir=1;
 void at(int a=0,int b=0,int facing=1){x=a;y=b;dir=facing;}
 void dot(int a,int b,int tone){
  int u=W/2+x+a*dir,v=base+y+b;
  if(u>=0&&u<W&&v>=0&&v<H)data[v][u]=tone;
 }
 void r(int a,int b,int w,int h,int tone){
  for(int i=b;i<b+h;i++)for(int j=a;j<a+w;j++)dot(j,i,tone);
 }
 void line(int u,int v,int a,int b,int c,int s=1){
  int len=std::max({1,abs(u-a),abs(v-b)});
  for(int k=0;k<=len;k++)r(int(roundf(u+(a-u)*k/float(len)))-s/2,int(roundf(v+(b-v)*k/float(len)))-s/2,s,s,c);
 }
 void oval(int a,int b,int w,int h,int c){
  for(int j=-h;j<=h;j++){
   int span=int(roundf(w*sqrtf(std::max(0.f,1-j*j/float(h*h)))));
   r(a-span,b+j,span*2+1,1,c);
  }
 }
 void poly(int c,std::initializer_list<int> points){
  int n=points.size()/2;
  auto p=points.begin();int low=p[1],high=p[1];
  for(int i=1;i<n;i++){low=std::min(low,p[i*2+1]);high=std::max(high,p[i*2+1]);}
  for(int j=low;j<=high;j++){
   int cuts[64],count=0;
   for(int i=0;i<n;i++){
    int k=(i+1)%n;
    int a=p[i*2],b=p[i*2+1],u=p[k*2],v=p[k*2+1];
    if((b<=j&&v>j)||(b>j&&v<=j))cuts[count++]=int(roundf(a+(j-b)*float(u-a)/(v-b)));
   }
   std::sort(cuts,cuts+count);
   for(int i=0;i+1<count;i+=2)r(cuts[i],j,cuts[i+1]-cuts[i]+1,1,c);
  }
 }
 void jewel(int a,int b,int size,int color){
  for(int k=-size;k<=size;k++)r(a-size+abs(k),b+k,(size-abs(k))*2+1,1,color);
  r(a-size/2,b-size/2,std::max(1,size/2),std::max(1,size/2),0xfff8cf);
 }
 void star(int a,int b,int size,int c){
  line(a-size,b,a+size,b,c);line(a,b-size,a,b+size,c);
  jewel(a,b,std::max(1,size/2),c);
 }
 void blit(Image& image,int l,int t,int w,int h,int foot,int outline=0x130f24){
  auto out=static_cast<Color*>(image.data);
  for(int v=0;v<h;v++)for(int u=0;u<w;u++){
   int i=v+base-foot,j=u+(W-w)/2;
   if(i<0||i>=H||j<0||j>=W)continue;
   int c=data[i][j];
   if(!c&&i>0&&i+1<H&&j>0&&j+1<W&&(data[i][j-1]||data[i][j+1]||data[i-1][j]||data[i+1][j]))c=outline;
   if(c)out[(t+v)*image.width+l+u]=col(c);
  }
 }
};
