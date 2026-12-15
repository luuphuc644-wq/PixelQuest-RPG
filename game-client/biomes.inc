 // Fine ground detail is drawn once into the cached world texture.
 void floorTiles(int z,int base,int path,int accent){
  int left=roomX(),top=roomY();
  for(int b=top;b<top+960;b+=16)for(int a=left;a<left+1600;a+=16){
   int k=scatter(a,b)%997,u=a+k%11,v=b+k/17%11;
   int bend=sin(a*.009f)*(z?47:14)+cos(a*.021f)*9;
   int delta=std::min(abs(b-464-bend),abs(b-1408+bend));
   int meander=int(cos(b*.012f)*(z?61:18));
   delta=std::min(delta,abs(a-1990-meander));
   if(!z)delta=std::min(abs(b-373-bend),std::min(abs(a-560-meander),abs(a-957+meander))+15);
   if(z&&a>3200)delta=std::min(delta,abs(a-4070-meander));
   if(z==1)delta=std::min(delta,abs(a-860-meander)+22);
   int edge=delta+k%19-68;
   if(z<2){
    if(edge<0){
     int tint=edge>-15?(z?0x8b8153:0xbb965b):path;
     box(a,b,16,16,tint);
     if(k%4==0)box(u,v,5+k%7,3,tint+0x120e0b);
     if(k%14==2){box(u,v,12,6,tint-0x221815);box(u+1,v,10,4,tint+0x271d13);}
     if(k%7==2)box(u,v,4,3,tint-0x150f0d);
     if(edge<-10)continue;
    }else{
     int shade=int(2+1.1f*sin(a*.015f+b*.007f)+.8f*cos(b*.027f));
     box(a,b,16,16,base+shade*0x030502);
    }
    if(k%3==1||edge<2){
     int tone=z?0x214f47:0x477a46;
     for(int j=-1;j<=1;j++){
      int h=3+(k+17+j*17)%5;
      box(u+4*j,v-h,3,h+3,tone);box(u+5*j,v-h,3,h,z?0x5fa963:0x98c955);
     }
    }
    if(k%31==0)for(int i=0;i<3;i++){
     int xx=u+i*7,yy=v-i*7%11;
     box(xx,yy,3,7,0x327644);box(xx-2,yy-2,7,5,k%2?0xffcc66:0xffb1ae);
     box(xx,yy-4,3,5,cream);
    }
   }else if(z==2){
    int ridge=int(sin(a*.02f)+cos(b*.03f)+cos((a+b)*.019f)+3);
    box(a,b,16,16,edge<0?path-k%3*0x040407:base+ridge*0x040504);
    if(k%6==1){box(u,v,10,5,0x302e48);box(u+2,v-2,6,4,0x766c91);}
    if(k%133==0){
     for(int j=0;j<5;j++)box(u+3*j,v-j*3-(j%3)*2,4,5,j%3?0x279db9:accent);
    }
   }else if(!(b%32)){
    int offset=(b/32%2)*16;
    if(a%32)continue;
    int shade=(edge<0?path:base)+k%4*0x040404;
    box(a-offset,b,31,31,shade);
    box(a-offset,b+1,29,2,shade+0x0e0b0b);
    if(k%5==0)for(int i=0;i<4;i++)box(a-offset+6+i*4,b+6+i*3+(i%2)*3,5,4,shade-0x110c0b);
    if(z==5&&k%44==0)for(int i=0;i<8;i++){
     int xx=a+i*4,yy=b+8+int(sin(i*.8f)*4)+i*2;
     box(xx,yy,5,6,0x862b27);box(xx+1,yy+2,4,3,i%3?0xff843a:gold);
    }
   }
  }
 }
 void fortification(int a,int b,int w,int h,int z,int accent){
  DrawRectangle(a+9,b+12,w,h,Fade(BLACK,.28f));
  box(a,b,w,h,0x191831);
  if(z==2){
   // A broken lip and overlapping basalt faces hide the seams of the block.
   for(int j=0;j<h;j+=30){
    for(int i=0;i<w;i+=28){
     int n=scatter(a+i,b+j)%119,ww=std::min(36,w-i+4);
     int u=a+i-3,v=b+std::min(h,j+34),height=40+n%39;
     int shade=0x343350+(n%4)*0x07080a;
     tile(u,v-height,ww,height,0x191e38);
     tile(u+2,v-height+2,ww-5,height-8,shade);
     box(u+4,v-height+8,ww/3,height-22,shade+0x121728);
     tile(u,v-height,ww,16,shade+0x262746);
     box(u+5,v-height+1,ww/2,3,0x8b94c1);
     if(n%5==0)for(int k=0;k<5;k++)box(u+ww/2+k,v-height+12+k*4,4,5,k%3?0x25a4c6:0x87f5ff);
    }
   }
   return;
  }
  int dark[]={0,0,0x24203c,0x262338,0x2b1932,0x361e28};
  int stone[]={0,0,0x4a496b,0x504b64,0x59344e,0x66363a};
  for(int i=0;i<w;i+=24){
   int top=b-18-int(scatter(a+i,b)%7);
   int width=std::min(24,w-i);
   box(a+i,top,width,b+h-top-8,dark[z]);
   for(int v=top;v<b+h-22;v+=18){
    int shade=stone[z]+(scatter(a+i,v)%4)*0x050505;
    box(a+i,v,width-2,16,shade);
    box(a+i,v,width-3,3,shade+0x15121a);

   }

  }
  if(w<54||h<55)return;
  for(int u:{a+12,a+w-26}){
   box(u-3,b-33,22,h+32,0x19182b);
   box(u,b-26,15,h+16,stone[z]);box(u,b-18,4,h+4,stone[z]+0x211f20);
   for(int v:{b-35,b+h-23}){
    box(u-6,v,27,14,dark[z]);box(u-5,v+1,25,4,stone[z]+0x27211f);
   }
   if(z==3)for(int j=0;j<7;j++){box(u+2,b-18+j*9,10,13,0x282339);box(u+5,b-16+j*9,4,8,0x9a8890);}
   if(z>=4){box(u+2,b-17,10,42,0x2b1932);box(u+5,b-14,4,34,accent);}
  }
 }
 void villageTrim(int a,int b,int w,int h){
  int u=a+w/2,v=b+h;
  box(a,b+62,w,9,0xb96d44);
  for(int side:{-1,1}){
   int win=side<0?a+40:a+w-40;
   box(win-21,v-19,42,6,0x75402d);
   box(win-16,v-36,32,4,0x572f34);
   for(int i=0;i<7;i++){
    box(win-19+i*6,v-22-i%3*3,7,6,0x47733c);
    if(i%2)box(win-19+i*6,v-23-i%3*3,5,4,i%3?cream:0xed6773);
   }
   box(u+side*32-3,v-61,7,61,0x925234);
   for(int j=0;j<4;j++)box(u+side*(30-j*4)-3,v-61-j*4,7,8,0x683c35);
  }
  box(u-19,v-72,38,13,0x684033);box(u-16,v-69,32,9,gold);
  box(u-2,v-69,4,12,0x773e32);
  for(int i=-2;i<=2;i++)box(u+i*7,v-49,3,45,0x703c30);
  tile(u-29,v-4,58,10,0xb8865a);tile(u-34,v+4,68,8,0xd6aa79);
 }
 void detailsUnderfoot(int z){
  if(z<2)return;
  {
   int a=roomX(),b=roomY();
   if(z==4){
    for(int i=0;i<1600;i+=32){
     int px=a+i,py=b+424;
     box(px,py,32,112,0x441931);box(px,py+5,32,102,0x772143);
     for(int dy:{9,100}){box(px,py+dy,32,2,0xd88356);box(px+12,py+dy-3,7,7,0xffc36c);}
     if(i%128==0)glyph(Gem,px+16,py+56,0x9c3a54,4);
    }
   }
   for(int side:{-1,1}){
    int cx=a+790+side*416,cy=b+480+side*217;
    if(z==2||z==5){
     // Reflected minerals along underground pools, lava glows in the temple.
     for(int i=-168;i<168;i+=6){
      int r=int(68*sqrtf(1-i*i/28224.f)+sin(i*.07f)*9);
      int px=cx+i,py=cy+int(17*sin(i*.031f)+i*.22f);
      int n=scatter(px,py)%11;
      r=std::max(4,r+n);
      box(px,py-r,6,r*2,z==2?0x24273b:0x2d1a29);
      if(r<13)continue;
      box(px,py-r+5,6,2*r-10,z==2?0x25748a:0xb52f25);
      box(px,py-r+11,6,2*r-22,z==2?0x26546f:0xe54d28);
      if(n%3==0)box(px,py-r+12,6,4,z==2?0x5ee0d4:0xffc045);
      if(n%2==0)box(px,py+n*3-20,12,4,z==2?0x328899:0xff8f37);
     }
    }
    if(z==2||z==5)for(int i=-3;i<=3;i++){
     int px=cx+i*38,py=cy+i*7;
     tile(px-17,py-10,35,24,0x222039);
     tile(px-17,py-14,34,23,z==2?0x68658c:0x89443c);
     box(px-12,py-13,22,3,z==2?0x8288ad:0xce7548);
    }
    if(z==3){
     for(int i=-2;i<=2;i++){
      int px=cx+i*30,py=cy+int(20*sin(i));
      tile(px-10,py,22,32,0x262239);
      for(int j=0;j<3;j++)box(px-6,py+5+7*j,12,3,0x494661);
     }
    }
   }
  }
 }
 void masonry(int a,int b,int w,int h,int z){
  int u=a+w/2,v=b+h-12;
  int style=scatter(a,b)%3;
  if(z==3){
   // Ambient moss, heavy chains and alternating cells and stores.
   for(int i=0;i<w-15;i+=7){
    int k=scatter(a+i,b)%33;
    box(a+i,b-21,7,k,0x284247);
    box(a+i,b-21,5,k/2+3,0x547050);
   }
   for(int j=0;j<12;j++){
    int px=a+12+(w-24)*j/11,py=b+13+int(24*sin(PI*j/11));
    tile(px-6,py-5,13,12,0x171528);box(px-4,py-3,9,6,0x818094);
    box(px-2,py-2,5,4,0x231e38);
   }
   if(style==1){
    for(int j:{0,1,2}){
     int px=u-36+(j==2?17:j*36),py=v-(j==2?65:33);
     tile(px,py,36,34,0x342432);box(px+3,py+3,30,27,0x76472f);
     for(int k=0;k<6;k++){box(px+4+k*4,py+k*4+3,5,6,0xc0844c);box(px+4+k*4,py+24-k*4,5,6,0xb27842);}
    }
   }else{
    tile(u-36,v-64,72,64,0x26223c);
    tile(u-32,v-60,64,60,0x0e1020);
    for(int k=-2;k<=2;k++){
     box(u+11*k-2,v-60,5,60,0x716d85);box(u+11*k-2,v-60,2,58,0xaba0a5);
    }
    box(u-34,v-24,68,7,0x4e4d66);
    tile(u-6,v-28,14,14,0xcf954e);box(u-1,v-25,4,7,0x463040);
    if(!style)for(int side:{-1,1})box(u+side*11+3,v-39,5,3,0xef595a);
   }
  }else if(z==4){
   // Lancet windows and pennants above the dark court.
   for(int i=0;i<w-8;i+=22){
    tile(a+i,b-44,16,22,0x372337);box(a+i,b-44,16,6,0x95616b);
   }
   if(style==1){
    box(u-20,v-80,40,70,0x902352);
    for(int i=0;i<10;i++)box(u-20+2*i,v-10+2*i,40-4*i,2,0x902352);
    box(u-25,v-81,50,5,gold);glyph(Gem,u,v-44,gold,3);
   }else for(int side:{-1,1}){
    int px=u+side*14;
    tile(px-13,v-80,26,75,0x21162d);
    for(int k=0;k<6;k++)box(px-11+k*2,v-82-k*3,22-k*4,8,0x21162d);
    box(px-9,v-79,18,67,0x843e91);box(px-6,v-74,12,56,0xe467a6);
    box(px-2,v-79,4,69,0x532242);
    for(int k=0;k<3;k++)box(px-10,v-65+k*18,20,4,0x50254b);
    DrawCircleGradient(px,v-48,51,Fade(col(0xff62ab),.34f),BLANK);
   }
  }else{
   // Tiered eaves, horned relief and molten spillway.
   for(int k=0;k<2;k++){
    int py=b-24-32*k;
    for(int i=0;i<7;i++){
     int r=w/2+9-4*i-k*12;
     box(u-r,py-5*i,r*2,6,i%2?0x302032:0x46293c);
     if(!i)box(u-r,py,r*2,4,0xce7441);
    }
    for(int sign:{-1,1})for(int i=0;i<4;i++)
     box(u+sign*(w/2+1-k*12+i*2)-4,py-i*5,10,6,0xf29d41);
   }
   tile(u-32,v-81,64,70,0x392131);
   tile(u-26,v-78,52,54,0x9c4c35);
   for(int side:{-1,1}){
    for(int i=0;i<6;i++){
     box(u+side*(19+i*3)-5,v-74-i*5,11-i,7,i>3?0xffdf74:0xd0813e);
     box(u+side*(5+3*i)-3,v-53-2*i,6,6,0xffbb37);
     box(u+side*(5+3*i)-3,v-54-2*i,5,3,cream);
    }
    box(u+side*15-3,v-33,6,11,0xffcf87);
   }
   box(u-15,v-40,30,13,0x431d26);
   for(int j=0;j<12;j++){
    int r=6+j/3;
    box(u-r,v-29+3*j,2*r,4,j%4?0xec5226:0xff9b31);box(u-3,v-29+3*j,6,4,0xffc647);
   }
   DrawEllipse(u,v+4,28,6,col(0xf46d2c));DrawEllipse(u,v+2,18,4,col(0xffbf3c));
   DrawCircleGradient(u,v-10,63,Fade(col(0xff7822),.5f),BLANK);
  }
 }
 void atmosphere(int ox,int oy){
  int z=zone();
  float t=GetTime();
  int hues[]={0xffcc65,0xfaff95,0x54dcff,0xff9b46,0xef629e,0xff7035};
  int hue=hues[z];
  if(!z){
   // Pennants between the eaves in the market square.
   for(int i=0;i<2;i++){
    int u=i?705:390,v=i?154:152,len=i?175:146;
    for(int k=0;k<len;k+=3){
     int a=u+k,b=v+22*sin(k*PI/len)+(i?k/6:-k/5);
     box(a,b,4,2,0x633c32);
     if(k%24)continue;
     int flag[]={0xd35449,0xffd16f,0x408894};
     for(int j=0;j<6;j++)box(a+j+sin(t*3+k)*j*.6f,b+j*3,14-2*j,3,flag[k/24%3]);
    }
   }
  }
  int idx=0;
  for(auto& p:map()["blocks"]){
   int a=p[0],b=p[1],w=p[2],h=p[3];idx++;
   if(a>ox+1360||a+w<ox-80||b+h<oy-40||b>oy+920||w>2200||h>1550)continue;
   if(!z&&idx<=5){
    for(int j=0;j<5;j++){
     float f=fmodf(.29f*t+j*.2f+idx*.4f,1.f);
     int d=6+14*f;
     DrawRectangle(a+w-45+f*34+6*sin(f*10),b-77-72*f,d,d,Fade(WHITE,.48f*(1-f)));
    }
    for(int side:{-1,1})DrawCircleGradient(a+w/2+side*(w/2-40),b+h-36,28,Fade(col(hue),.22f+.03f*sin(t*4)),BLANK);
   }else if(z>1){
    int u=a+w/2,v=b+h-47;
    if(z>=3){
     for(int side:{-1,1}){
      int px=u+side*(w/2-18),py=v+3;
      box(px-4,py,8,21,0x633232);box(px-8,py,16,5,gold);
      for(int j=0;j<6;j++)box(px-7+j+int(sin(t*8+j)*j*.45f),py-4*j,14-2*j,5,j>2?hue:0xffed9a);
      DrawCircleGradient(px,py,67+5*sin(t*8+u),Fade(col(hue),.39f),BLANK);
     }
    }else{
     DrawCircleGradient(u,v,100+11*sin(t*2+v),Fade(col(hue),.42f),BLANK);
     for(int i=0;i<3;i++)glyph(Star,u-19+19*i,v-6-int(18*sin(i+t*2)),cream,1);
    }
   }
  }
  if(z==1)for(int j=0;j<22;j++){
   int v=oy/40*40+j*40,u=roomX()+30+int(10*sin(t+j));
   box(u,v+int(5*sin(t*2+j)),13,2,0x68bbbb);
  }
  // Screen-sized particle layer, with camera displacement for depth.
  for(int i=0;i<48;i++){
   float f=fmodf(i*.618f+t*(.035f+.018f*(i%4)),1.f);
   int u=(i*419+4096-int(ox*.24f)+int(22*sin(t+i)))%1300;
   int v=720*(z<2?f:1-f);
   DrawRectangle(ox+u,oy+v,3+i%4,3,Fade(col(i%2?hue:cream),.78f*sin(f*PI)));
   if(i%7==0)DrawCircleGradient(ox+u,oy+v,14,Fade(col(hue),.18f*sin(f*PI)),BLANK);
  }
 }
