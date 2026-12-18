#define SDL_MAIN_HANDLED
#include <SDL.h>
#include "api.h"
static unsigned key(int k){
    switch(k){
    case SDLK_LEFT:case 'a':return LEFT_KEY;
    case SDLK_RIGHT:case 'd':return RIGHT_KEY;
    case SDLK_UP:case 'w':return UP_KEY;
    case SDLK_DOWN:case 's':return DOWN_KEY;
    case 'r':return RESET;
    case ' ':case SDLK_RETURN:return ACTION;
    default:return 0;
    }
}
int main(void){
    SDL_SetMainReady();
    if(SDL_Init(SDL_INIT_VIDEO)||boot())return 1;
    SDL_Window *win=SDL_CreateWindow("ABYSS 09  |  WASD / Arrows   Space: pause   R: restart",
        SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,W*3,H*3,SDL_WINDOW_RESIZABLE);
    if(!win)return 2;
    SDL_Renderer *r=SDL_CreateRenderer(win,-1,0);
    if(!r)return 3;
    SDL_RenderSetLogicalSize(r,W,H);
    SDL_Texture *tex=SDL_CreateTexture(r,SDL_PIXELFORMAT_ABGR8888,SDL_TEXTUREACCESS_STREAMING,W,H);
    if(!tex)return 4;
    unsigned pending=0,held=0,frame=0;
    int touch=0,x=0,y=0,quit=0;
    Uint32 next=SDL_GetTicks();
    while(!quit){
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            if(e.type==SDL_QUIT)quit=1;
            if(e.type==SDL_KEYDOWN&&!e.key.repeat){
                if(e.key.keysym.sym==SDLK_ESCAPE)quit=1;
                unsigned k=key(e.key.keysym.sym);
                if(k)pending=k;
                if(k<16)held=k;
            }
            if(e.type==SDL_KEYUP&&key(e.key.keysym.sym)==held)held=0;
            if(e.type==SDL_MOUSEBUTTONDOWN){
                x=e.button.x;y=e.button.y;
                pending=e.button.button==SDL_BUTTON_RIGHT?ACTION:steer(x,y);
                touch=pending!=ACTION;
            }
            if(e.type==SDL_MOUSEMOTION){x=e.motion.x;y=e.motion.y;}
            if(e.type==SDL_MOUSEBUTTONUP)touch=0;
            if(e.type==SDL_WINDOWEVENT&&e.window.event==SDL_WINDOWEVENT_FOCUS_LOST){
                held=touch=0;pending=state()==1?ACTION:0;
            }
        }
        if(SDL_TICKS_PASSED(SDL_GetTicks(),next)){
            next=SDL_GetTicks()+100;
            if(tick(pending?pending:touch&&state()==1?steer(x,y):held))return 5;
            pending=0;
        }
        SDL_UpdateTexture(tex,NULL,render(frame++),W*4);
        SDL_RenderClear(r);SDL_RenderCopy(r,tex,NULL,NULL);SDL_RenderPresent(r);
        if(SDL_getenv("ABYSS_SMOKE")&&frame==3)quit=1;
        SDL_Delay(33);
    }
    SDL_DestroyTexture(tex);SDL_DestroyRenderer(r);SDL_DestroyWindow(win);SDL_Quit();
    return 0;
}
