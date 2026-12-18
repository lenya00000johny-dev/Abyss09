#ifndef VIDEO_H
#define VIDEO_H
#include "game.h"
enum { W=320, H=248 };
/* Packed little-endian RGBA for SDL and browser ImageData. */
static uint32_t pixels[H*W];
static uint32_t rgb(unsigned c) {
    return 0xff000000u | ((c&255)<<16) | (c&0xff00) | (c>>16);
}
static void box(int x,int y,int w,int h,unsigned color){
    uint32_t c=rgb(color);
    for(int j=y;j<y+h;j++) for(int i=x;i<x+w;i++)
        if((unsigned)i<W && (unsigned)j<H) pixels[j*W+i]=c;
}
static const uint8_t font[][5]={
 {30,5,5,5,30},{31,21,21,21,10},{14,17,17,17,10},{31,17,17,17,14},
 {31,21,21,21,17},{31,5,5,5,1},{14,17,21,21,29},{31,4,4,4,31},
 {17,17,31,17,17},{8,16,16,16,15},{31,4,10,17,0},{31,16,16,16,16},
 {31,2,4,2,31},{31,2,4,8,31},{14,17,17,17,14},{31,5,5,5,2},
 {14,17,21,9,22},{31,5,5,13,18},{18,21,21,21,9},{1,1,31,1,1},
 {15,16,16,16,15},{7,8,16,8,7},{31,8,4,8,31},{17,10,4,10,17},
 {1,2,28,2,1},{17,25,21,19,17},
 {14,17,17,17,14},{0,18,31,16,0},{25,21,21,21,18},{17,21,21,21,10},
 {7,4,4,4,31},{23,21,21,21,9},{14,21,21,21,8},{1,1,25,5,3},
 {10,21,21,21,10},{2,21,21,21,14},{16,8,4,2,1},{4,4,4,4,4}
};
#define WHITE 0xe6fcff
#define MINT 0x62f9d0
#define GOLD 0xffc553
#define PINK 0xff638f
static void label(int x,int y,const char *t,int scale,unsigned color){
    for(;*t;t++,x+=6*scale){
        if(*t==' ')continue;
        int n=*t>='A'?*t-'A':*t=='/'?36:*t=='-'?37:*t-'0'+26;
        if(n<0||n>37)continue;
        for(int a=0;a<5;a++)for(int b=0;b<5;b++)
            if(font[n][a]&(1<<b))box(x+a*scale,y+b*scale,scale,scale,color);
    }
}
static void center(int y,const char *t,int scale,unsigned c){
    int len=0;while(t[len])len++;
    label((W-(6*len-1)*scale)/2,y,t,scale,c);
}
static void number(int x,int y,unsigned v,int digits,unsigned c){
    char t[9];t[digits]=0;
    while(digits){t[--digits]='0'+v%10;v/=10;}
    label(x,y,t,2,c);
}
static const unsigned palette[]={0,0x091633,0xe08035,GOLD,0xffed91,
    0x2a719b,MINT,WHITE,0xb73982,PINK,0xffb4cd,0x956be9,0x3964be};
static void sprite(int x,int y,const char *art,int w,int flip){
    for(int i=0;art[i];i++){
        int n=art[i]-'0';
        if(n)box(x+(flip?w-1-i%w:i%w),y+i/w,1,1,palette[n]);
    }
}
static const char sub[]=
 "0000011111000000"
 "0000013000000000"
 "0001133311100000"
 "1001444433311000"
 "1314333316663100"
 "1233333316763310"
 "1313222215562210"
 "1001222221122100"
 "0000111111111000"
 "0000012201220000";
static const char jelly[]=
 "0000099900000"
 "0009:::::9000"
 "009::99999900"
 "09:9999999990"
 "0999119991190"
 "0899119991190"
 "0889999999980"
 "0088899988800"
 "0090080800900"
 "0900090900090"
 "0900900090090";
static int tx(unsigned i){return 7+18*(i%17);}
static int ty(unsigned i){return 25+18*(i/17);}
static void reef_tile(int x,int y,unsigned i){
    int top=i<17||game.cell[V_board+i-17]!=1;
    box(x,y,18,18,0x102440);
    box(x,y,17,16,0x173752);
    box(x+2,y+3,14,11,0x214662);
    box(x+2,y+11,10,4,0x183351);
    box(x+3+i%5,y+5,5,2,0x2e5870);
    box(x+12,y+9,2,2,0x15324c);
    if(top){
        box(x,y,18,2,0x398e90);
        box(x+2,y,9,1,0x58c2ab);
        box(x+12,y+2,5,2,0x237877);
        if(i%3==0 && y>30){
            unsigned c=i%2?0xff8776:0x33c3a4;
            box(x+7,y-5,2,6,c);box(x+4,y-3,4,2,c);
            box(x+4,y-5,1,2,c);box(x+8,y-2,4,1,c);
            box(x+11,y-4,2,3,c);
        }
    }
}
static void draw(unsigned frame){
    box(0,0,W,H,0x071326);
    for(int y=25;y<223;y++){
        unsigned water=0x0c3653u-(unsigned)((y-25)/12)*0x0202u;
        box(7,y,306,1,water);
    }
    for(int k=0;k<120;k++){
        int x=10+(k*173)%299,y=27+(k*57+396-frame/3%198)%198;
        box(x,y,1,1,k%4?0x246186:0x559aa7);
    }
    for(unsigned i=0;i<187;i++){
        int x=tx(i),y=ty(i);
        if(game.cell[V_board+i]==1)reef_tile(x,y,i);
        if(game.cell[V_board+i]==2){
            int f=(frame/5+i)%4;
            y+=(f==1)-(f==3);
            box(x+5,y+5,8,8,0x245377);box(x+6,y+6,6,6,0x8a7ad8);
            box(x+5,y+7,8,4,0xc5bcfc);box(x+7,y+5,4,7,WHITE);
            box(x+6,y+7,5,3,WHITE);box(x+8,y+6,1,1,0xffffff);
            if(!f){box(x+12,y+2,1,5,WHITE);box(x+10,y+4,5,1,WHITE);}
        }
    }
    int dx=tx(S(dock)),dy=ty(S(dock));
    unsigned beacon=S(collected)==9?GOLD:MINT;
    box(dx,dy,18,18,beacon);box(dx+2,dy+2,14,14,0x103956);
    label(dx+4,dy+4,"H",2,beacon);
    for(int i=0;i<3;i++){
        unsigned loc=game.cell[V_enemy+i];
        sprite(tx(loc)+2,ty(loc)+3+(frame/4+i)%2,jelly,13,frame/4%2);
    }
    if(!S(shield)||frame%4<3)
        sprite(tx(S(player))+1,ty(S(player))+4,sub,16,S(facing));
    label(8,9,"DIVE",1,MINT);number(37,6,S(stage),1,WHITE);
    label(61,9,"AIR",1,MINT);box(84,7,68,8,0x1c3950);
    box(85,8,(int)S(oxygen)*66/700,6,S(oxygen)<120?PINK:MINT);
    number(166,6,S(collected),1,WHITE);label(178,6,"/9",2,0xb3a2fa);
    for(unsigned i=0;i<3;i++)box(213+i*8,7,5,8,i<S(lives)?PINK:0x283751);
    number(253,6,S(points),5,GOLD);
    center(232,S(collected)==9?"RETURN TO THE GATE":"COLLECT NINE PEARLS",2,S(collected)==9?GOLD:MINT);
    if(S(mode)!=1){
        unsigned mode=S(mode);
        const char *title=mode==0?"ABYSS 09":mode==2?"PAUSED":mode==3?"DIVE LOST":mode==4?"SALVAGED":"DOCKED";
        unsigned accent=mode==3?PINK:mode==4?GOLD:MINT;
        box(39,82,246,94,0x061022);box(37,79,246,94,accent);
        box(39,81,242,90,0x0a1931);
        box(45,87,230,1,0x214969);box(45,164,230,1,0x214969);
        center(95,title,4,accent);
        center(125,mode==0?"PEARL RECOVERY UNIT":mode==2?"SONAR ON HOLD":mode==3?(S(lives)?"OUT OF AIR":"HULL BREACH"):mode==4?"ALL 27 PEARLS FOUND":"NINE PEARLS SECURED",1,WHITE);
        center(144,mode==0?"START DIVE":mode==2?"RESUME":mode==5?"NEXT REEF":"PLAY AGAIN",2,GOLD);
    }
}
#endif
