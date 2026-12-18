#include "pacman.h"

Mapa mapa;
Ushort comida=0;

void map_new() {
    char* laberinto[] = {   "###########################",
                            "#............#............#",
                            "#.####.#####.#.#####.####.#",
                            "#O####.#####.#.#####.####O#",
                            "#.........................#",
                            "#.####.#.#########.#.####.#",
                            "#......#...........#......#",
                            "######.#####.#.#####.######",
                            "#......#...........#......#",
                            "######.#####   #####.######",
                            " ........#gg   gg#........ ",
                            "######.#############.######",
                            "#......#....fpf....#......#",
                            "######.#####.#.#####.######",
                            "#......#...........#......#",
                            "#.####.#.#########.#.####.#",
                            "#.........................#",
                            "#O####.#####.#.#####.####O#",
                            "#.####.#####.#.#####.####.#",
                            "#............#............#",
                            "###########################"
    }; 
    for(Uchar f=0;f<LABH;f++) {
        char* p=laberinto[f];
        Uchar c=0;
        while(*p!='\0') {
            Localizacion* l=&(mapa[c][f]);
            *l=(Localizacion){0,0,0,0,0,0,0,0};
            switch(*p) {
                case LPUN:
                    l->punto=1;
                    ++comida;
                    break;
                case LBOL:
                    l->bola=1;
                    ++comida;
                    break;
                case LPAR:
                    l->pared=1;
                    break;
                case LFAN:
                    l->casa_fantasma=1;
                    break;
                case LPAC:
                    l->casa_pacman=1;
                    break;
                case LFRU:
                    l->casa_fruta=1;
                    break;
            }
            p++;
            c++;
        }
    }       
}

Uchar map_get(Posicion p,Localizacion* l) {
    if(p.x>=0 && p.x<LABW && p.y>=0 && p.y<LABH) {
        *l=mapa[p.x][p.y];
        return 1;
    }
    return 0;
}

#include <stdio.h> //dbg

Uchar map_sal(Posicion p,Uchar* sal) {
    Uchar nsal=*sal=0;
    Localizacion l;
    if(map_get(p,&l)) {
        printf("Padre %i,%i\n",p.x,p.y);//dbg
        for(Uchar dir=UP;dir<=DOWN;dir=dir<<1) {
            Posicion n=pos_dir(p,dir);
            printf("%i,%i",n.x,n.y);//dbg
            Localizacion ln;
            if(map_get(n,&ln) && (ln.pared==0)) {
                printf(" localizacion=%i",ln.pared);//dbg
                printf(" no hay pared\n");//dbg
                *sal|=dir;
                ++nsal;
            } else printf(" hay pared\n");//dbg
        }
    }
    return nsal;
}

void map_shw() {
    const int CI=(COLS-LABW)/2;
    const int FI=(ROWS-LABH)/2;
    for(Uchar f=0;f<LABH;f++) {
        for(Uchar c=0;c<LABW;c++) {
            Localizacion l=mapa[c][f];
            char ch=0;
            if(l.pared) {
                BKG=BLUE;
                ch=' ';
            } else if(l.punto || l.bola) {
                INK=WHITE;
                ATR=BOLD;
                ch=(l.punto)?'.':'o';
            }
            if(ch) {
                ROW=f+FI;
                COL=c+CI;
                printc(ch);
                ATR=NONE;
                INK=BKG=NONE;
            }
        }
    }
}

