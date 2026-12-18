#include <assert.h>
#include <stdio.h>
#include "game.h"

static void unit(void){
    Machine m={0};
    uint8_t math[]={PUSH,1,1,PUSH,4,0,MUL,0,0,STORE,2,0,STOP,0,0};
    assert(execute(&m,math,sizeof math)==OK && m.cell[2]==1028);
    uint8_t bad[][9]={
        {JUMP,0,0}, {LOAD,0,2}, {ADD,0,0}, {255,0,0},
        {PUSH,7,0,PUSH,0,0,QUOT,0,0}, {JUMP,1,0},
        {PUSH,0,2,FETCH,0,0}, {PUSH,1,0,JUMP,0,0}
    };
    int expected[]={TIMEOUT,BAD_ADDRESS,BAD_STACK,BAD_OPCODE,ZERO_DIV,BAD_PC,BAD_ADDRESS,BAD_STACK};
    for(int i=0;i<8;i++) assert(execute(&m,bad[i],9)==expected[i]);
    assert(execute(&m,math,2)==BAD_PC);
}
static void integration(void){
    assert(!init_game() && S(mode)==0);
    assert(!step(ACTION) && S(mode)==1);
    assert(!step(LEFT_KEY) && S(player)==18);
    for(int i=0;i<3;i++)assert(!step(RIGHT_KEY));
    assert(S(collected)==1 && S(points)==100);
    assert(!step(LEFT_KEY) && !step(RIGHT_KEY) && S(points)==100);
    unsigned air=S(oxygen);
    assert(!step(ACTION) && S(mode)==2);
    assert(!step(DOWN_KEY) && S(oxygen)==air && S(player)==21);
    assert(!step(ACTION) && S(mode)==1);
    S(player)=S(enemy)-1;
    assert(!step(RIGHT_KEY) && S(lives)==2 && S(player)==S(dock));
    S(player)=S(enemy);
    assert(!step(0) && S(lives)==2);
    assert(!step(RESET));
    for(int i=0;i<700;i++)assert(!step(0));
    assert(S(mode)==3 && S(oxygen)==0);
    assert(!step(ACTION) && S(stage)==1 && S(lives)==3);
    for(int i=1;i<=3;i++){
        S(collected)=9;
        assert(!step(0));
        if(i<3)assert(S(mode)==5 && !step(ACTION) && S(stage)==(unsigned)i+1);
        else assert(S(mode)==4);
    }
}
static uint32_t seed=0x4209;
static uint32_t random32(void){
    seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;
    return seed;
}
static void properties(void){
    static const unsigned keys[]={0,1,2,4,8,1,2,4,8,0,0,0,0,0,0,16};
    uint32_t hash=2166136261u;
    assert(!init_game());
    for(int n=0;n<50000;n++){
        unsigned k=keys[random32()%16];
        if(S(mode)!=1)k=ACTION;
        assert(!step(k));
        assert(S(player)<187 && game.cell[V_board+S(player)]!=1);
        assert(S(oxygen)<=700 && S(lives)<=3 && S(stage)>=1 && S(stage)<=3);
        unsigned left=0;
        for(unsigned i=0;i<187;i++)left+=game.cell[V_board+i]==2;
        assert(left+S(collected)==9);
        for(unsigned i=0;i<3;i++){
            unsigned p=game.cell[V_enemy+i];
            assert(p<187 && game.cell[V_board+p]!=1);
        }
        for(unsigned i=0;i<VM_CELLS;i++)hash=(hash^game.cell[i])*16777619u;
    }
    printf("50000 ticks: %08x\n",hash);
}
int main(void){
    unit();integration();properties();
    puts("VM, integration and property tests passed");
    return 0;
}
