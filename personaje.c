#include "pacman.h"

Personaje personaje[PERSONAJES];
Uchar fanvel=RVPF;
Ushort fanpun=0;
Ushort score=0;
Uchar flag=0;

void per_new() {
    for(Uchar k=PACMAN;k<=CLYDE;k++) {
        Personaje* p=personaje+k;
        p->estado=NORMAL;
        Uchar pos=0;
        for(Uchar i=0;i<LABW && !pos;i++) {
            for(Uchar j=0;j<LABH && !pos;j++) {
                Localizacion* l=&(mapa[i][j]);
                if(k==PACMAN && l->casa_pacman==1) {
                    p->posicion=(Posicion){i,j};
                    pos=1;
                    l->hay_personaje=1;
                } else if(k!=PACMAN && l->casa_fantasma==1 && !l->hay_personaje) {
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
    for(Uchar k=PACMAN;k<=CLYDE;k++) {
        char chr=0;
        Personaje p=personaje[k];
        if(p.estado==NORMAL) { 
            if(k==PACMAN) {
                INK=YELLOW;
                ATR=BOLD;
                chr='@';
            } else {
                INK=(k==1)?RED:(k==2)?MAGENTA:(k==3)?CYAN:GREEN;
                ATR=BOLD;
                chr='A';
            }
        } else if(p.estado==MIEDOSO) {
            if(k>=BLINKY && k<=CLYDE) {
                INK=BLUE;
                ATR=BOLD;
                chr='A';
            }
        } else if(p.estado==MUERTO) {
            if(k>=BLINKY && k<=CLYDE) {
                INK=WHITE;
                ATR=BOLD;
                chr='"';
            }
        }
        if(chr) {
            COL=p.posicion.x+CI;
            ROW=p.posicion.y+FI;
            printc(chr);
            ATR=NONE;
            INK=BKG=BLACK;
        }
    }
}

static Uchar per_in_pos(Posicion p) {
    //devuelve el numero de personaje que esta en esa posicion
    Uchar k=PACMAN;
    for(;k<=CLYDE;k++) {
        if(pos_equ(personaje[k].posicion,p)) break;
    }
    return k;
}

Uchar per_can_mov(Uchar numper,Posicion* f) {
    if(f->x<0) f->x=LABW-1;
    if(f->x>=LABW) f->x=0;
    Localizacion* l=&(mapa[f->x][f->y]);
    Personaje* p=personaje+numper;
    Uchar move=0;
    if(l->hay_personaje) {
        Uchar choca=per_in_pos(*f);
        if(choca<=CLYDE) {
            Personaje* c=personaje+choca;
            if(numper==PACMAN) {
                if(c->estado==NORMAL) p->estado=MUERTO;
                else if(c->estado==MIEDOSO) {
                    c->estado=MUERTO;
                    fanpun=(fanpun==0)?FANTASMA:fanpun*2;
                    score+=fanpun;
                }
            } else if(choca==PACMAN) {
                if(p->estado==NORMAL) c->estado=MUERTO;
                else if(p->estado==MIEDOSO)  {
                    p->estado=MUERTO;
                    fanpun=(fanpun==0)?FANTASMA:fanpun*2;
                    score+=fanpun;
                }
            }
        }
    } else if(l->punto) {
        move=1;
        if(numper==PACMAN) {
            score+=PUNTO;
            --comida;
            l->punto=0;
        }
    } else if(l->bola) {
        move=1;
        if(numper==PACMAN) {
            score+=BOLA;
            --comida;
            l->bola=0;
            for(Uchar k=BLINKY;k<=CLYDE;k++) {
                (personaje+k)->estado=MIEDOSO;
            }
            flag|=FMIEDO;
        }
    }
    move=(move)?move:(l->pared)?0:1;
    return move;
}

void per_mov() {
    static Uchar paccmov=RVPC;
    static Uchar fancmov=0;
    Uchar move=0;
    for(Uchar k=PACMAN;k<=CLYDE;k++) {
        if(k==PACMAN) {
            pac_key();
            if(paccmov>=RVPC) {
                paccmov=0;
                pac_mov();
            } else paccmov++;
        } else if(k!=PACMAN) {
            if(k==BLINKY) {
                if(fancmov>=fanvel) {
                    move=1;
                    fancmov=0;
                }
                else fancmov++;
            }
            if(move) {
                //fan_mov(k);
            }
        }
    }
}

