#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include "game.h"
static volatile sig_atomic_t done;
static void stop(int sig){(void)sig;done=1;}
static void paint(void){
    static const char *states[]={"SPACE: dive","Find 9 pearls, return to H","SPACE: resume","Lost! SPACE: retry","Victory! SPACE: replay","SPACE: next reef"};
    printf("\033[H\033[96mABYSS 09\033[0m   Reef %u   Score %05u\033[K\n",S(stage),S(points));
    printf("Air %2us   Hull %u   Pearls %u/9\033[K\n",(S(oxygen)+9)/10,S(lives),S(collected));
    for(unsigned i=0;i<187;i++){
        unsigned t=game.cell[V_board+i];
        const char *c=t==1?"\033[36m##":t==2?"\033[97m<>":"  ";
        if(i==S(dock))c="\033[92mH ";
        for(int j=0;j<3;j++)if(game.cell[V_enemy+j]==i)c="\033[91m@@";
        if(i==S(player))c=S(facing)?"\033[93m<=":"\033[93m=>";
        fputs(c,stdout);
        if(i%17==16)puts("\033[0m\033[K");
    }
    printf("%s\033[K\nWASD move | Space pause | R reset | Q quit\033[K\n",states[S(mode)]);
    fflush(stdout);
}
int main(void){
    struct termios old,raw;
    if(init_game())return 1;
    if(tcgetattr(0,&old)){paint();return 0;}
    raw=old;raw.c_lflag&=~(ICANON|ECHO);raw.c_cc[VMIN]=0;raw.c_cc[VTIME]=0;
    signal(SIGINT,stop);signal(SIGTERM,stop);
    if(tcsetattr(0,TCSANOW,&raw))return 2;
    fputs("\033[2J\033[?25l",stdout);
    int err=0;
    while(!done){
        unsigned char buf[64];
        ssize_t n=read(0,buf,sizeof buf);
        unsigned key=0;
        for(ssize_t i=0;i<n;i++){
            int c=buf[i];
            if(c==27 && i+2<n && buf[i+1]=='['){
                c=buf[i+2];i+=2;
                if(c>='A'&&c<='D')c="wsda"[c-'A'];
            }
            switch(c){
            case 'q':done=1;break;
            case 'a':key=LEFT_KEY;break;
            case 'd':key=RIGHT_KEY;break;
            case 'w':key=UP_KEY;break;
            case 's':key=DOWN_KEY;break;
            case ' ':case 10:key=ACTION;break;
            case 'r':key=RESET;break;
            }
        }
        if((err=step(key)))break;
        paint();
        nanosleep(&(struct timespec){0,100000000},NULL);
    }
    tcsetattr(0,TCSANOW,&old);puts("\033[0m\033[?25h");
    return err;
}
