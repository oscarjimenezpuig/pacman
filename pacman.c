#include <stddef.h>

#include "pacman.h"

//Posicion

Posicion pos_dir(const Posicion p,const Uchar d) {
    Posicion cp=p;
    Uchar dir=d;
    for(Uchar cd=UP;cd<=RIGHT && dir;cd=cd<<1) {
        if(cd & dir) {
            switch(cd) {
                case UP: 
                    cp.y--;
                    break;
                case DOWN:
                    cp.y++;
                    break;
                case LEFT:
                    cp.x--;
                    break;
                case RIGHT:
                    cp.x++;
                    break;
            }
            dir&=(~cd);
        }
    }
    return cp;
}

Uchar dir_pos(Posicion d,Posicion o) {
    Uchar dir=0;
    dir|=(d.x>o.x)?RIGHT:(d.x<o.x)?LEFT:0;
    dir|=(d.y<o.y)?UP:(d.y>o.y)?DOWN:0;
    return dir;
}

Uchar pos_equ(Posicion a,Posicion b) {
    return (a.x==b.x && a.y==b.y);
}

//Mapa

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
                            "######.#...........#.######",
                            "######.#####   #####.######",
                            "      ..#gg     gg#..      ",
                            "######.#############.######",
                            "######.#....fpf....#.######",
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

void map_shw() {
    const int CI=(COLS-LABW)/2;
    const int FI=(ROWS-LABH)/2;
    for(Uchar f=0;f<LABH;f++) {
        for(Uchar c=0;c<LABW;c++) {
            Localizacion l=mapa[c][f];
            char ch=0;
            if(l.pared) {
                INK=BLUE;
                ATR=REVERSE;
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
            }
        }
    }
}

//Personajes

Personaje personaje[PERSONAJES];

void per_new() {
    for(Uchar k=0;k<PERSONAJES;k++) {
        Personaje* p=personaje+k;
        p->estado=NORMAL;
        Uchar pos=0;
        for(Uchar i=0;i<LABW && !pos;i++) {
            for(Uchar j=0;j<LABH && !pos;j++) {
                Localizacion* l=&(mapa[i][j]);
                if(k==0 && l->casa_pacman) {
                    p->posicion=(Posicion){i,j};
                    pos=1;
                    l->hay_personaje=1;
                } else if(l->casa_fantasma && !l->hay_personaje) {
                    p->posicion=(Posicion){i,j};
                    pos=1;
                    l->hay_personaje=1;
                }
            }
        }
    }
}

void per_shw() {
    const int CI=(COLS-LABW)/2;
    const int FI=(ROWS-LABH)/2;
    for(Uchar k=0;k<PERSONAJES;k++) {
        char chr=0;
        Personaje p=personaje[k];
        if(p.estado==NORMAL) {
            if(k==0) {
                INK=YELLOW;
                ATR=BOLD;
                chr='@';
            } else {
                BKG=(k==1)?RED:(k==2)?MAGENTA:(k==3)?CYAN:GREEN;
                INK=WHITE;
                ATR=BOLD;
                chr=168;
            }
        }
        if(chr) {
            COL=p.posicion.x+CI;
            ROW=p.posicion.y+FI;
            printc(chr);
        }
    }
}

void curse() {
    map_new();
    per_new();
    map_shw();
    per_shw();
    listen(INPUT);
}
    
