#ifndef ABYSS_GAME_H
#define ABYSS_GAME_H
#include "vm.h"
#include "rom.h"
enum { LEFT_KEY=1, RIGHT_KEY=2, UP_KEY=4, DOWN_KEY=8, ACTION=16, RESET=32 };
static Machine game;
#define S(k) game.cell[V_##k]
static inline int step(unsigned keys) {
    S(keys)=keys;
    return execute(&game,program,sizeof program);
}
static inline int init_game(void) {
    for(unsigned i=0;i<VM_CELLS;i++) game.cell[i]=0;
    for(unsigned i=0;i<sizeof reef;i++) game.cell[V_layout+i]=reef[i];
    int err=step(RESET);
    S(mode)=0;
    return err;
}
#endif
