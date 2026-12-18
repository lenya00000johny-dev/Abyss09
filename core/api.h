#ifndef ABYSS_API_H
#define ABYSS_API_H
#include "video.h"
int boot(void){return init_game();}
int tick(unsigned keys){return step(keys);}
unsigned state(void){return S(mode);}
unsigned peek(unsigned i){return i<VM_CELLS?game.cell[i]:0;}
uint32_t *render(unsigned frame){draw(frame);return pixels;}
unsigned steer(int x,int y){
    if(S(mode)!=1)return ACTION;
    int dx=x-tx(S(player))-9,dy=y-ty(S(player))-9;
    int ax=dx<0?-dx:dx,ay=dy<0?-dy:dy;
    if(ax<9&&ay<9)return 0;
    if(ax>ay)return dx<0?LEFT_KEY:RIGHT_KEY;
    return dy<0?UP_KEY:DOWN_KEY;
}
unsigned score(void){return S(points);}
unsigned hull(void){return S(lives);}
unsigned pearls(void){return S(collected);}

#endif
