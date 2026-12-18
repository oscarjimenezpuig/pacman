#include "pacman.h"

#include <stdio.h>

#define POTENCIALES (LABW*LABH)

#define PUP (Potencial){{0,0},POTENCIALES+1}
#define PDOWN (Potencial){{0,0},-1};

typedef struct {
    struct {
        Uchar hijos : 4;
        Uchar padres : 4;
    };
    short valor;
} Potencial;

typedef Potencial Potenciales[POTENCIALES];

Potenciales potenciales;

static Uchar pot_is_up(Potencial p) {
    return (p.valor==(POTENCIALES+1));
}

static Uchar pot_is_down(Potencial p) {
    return (p.valor==-1);
}

static Potencial* pot_get(Posicion p) {
    if(p.x>=0 && p.x<LABW && p.y>=0 && p.y<LABH) {
        return potenciales+(p.x+p.y*LABH);
    }
    return NULL;
}

static void pot_ini() {
    //define los potenciales iniciales a partir del mapa
    Potencial* p=potenciales;
    while(p!=potenciales+POTENCIALES) {
        int val=p-potenciales;
        Posicion pos={val%LABW,val/LABW};
        Localizacion l;
        if(map_get(pos,&l)) {
            if(l.pared || (l.hay_personaje && !pos_equ(pos,personaje->posicion))) {
                *p=PDOWN;
            } else {
                *p=PUP;
            }
        }
        p++;
    }
}

static void pot_unset(Posicion p,Uchar dir) {
    //quita la direccion dada y si no tiene hijos lo elimina
    Potencial* pot=pot_get(p);
    if(pot) {
        pot->hijos&=(~dir);
        if(pot->hijos==0) {
            for(Uchar dir=UP;dir<=DOWN;dir=dir<<1) {
                if(dir & pot->padres) {
                    Posicion np=pos_dir(p,dir);
                    if(np.x<0) np.x=LABW-1;
                    else if(np.x>=LABW) np.x=LABW-1;
                    pot_unset(np,8/dir);
                }
            }
            *pot=PUP;
        }
    }
}

static void pot_set(Posicion p,Ushort paso,Uchar direccion,Posicion l) {
    //Pone un potencial nuevo en una posicion
    if(!pos_equ(p,l)) {
        Potencial* pot=pot_get(p);
        *pot=(Potencial){{0,(direccion)?8/direccion:0},paso};
        for(Uchar dir=UP;dir<=DOWN;dir=dir<<1) {
            Posicion np=pos_dir(p,dir);
            if(np.x<0) np.x=LABW-1;
            else if(np.x>=LABW) np.x=0;
            Potencial* npot=pot_get(np);
            if(npot) {
                if(npot->valor==paso+1) {
                    pot->hijos|=dir;
                    npot->padres|=(8/dir);
                } else if(npot->valor>paso+1) {
                    pot_unset(np,0);
                    pot_set(np,paso+1,dir,l);
                }
            }
        }
        pot_unset(p,0);
    }
}

static void pot_prt() {
    Potencial* p=potenciales;
    while(p!=potenciales+POTENCIALES) {
        if(p!=potenciales && ((p-potenciales)%LABW)==0) printf("\n");
        if(pot_is_up(*p)) printf(" ");
        else if(pot_is_down(*p)) printf("#");
        else printf("+");
        p++;
    }
    printf("\n");
}

//dbg

int main() {
    map_new();
    Posicion inicio={1,1};
    Posicion final={2,2};
    pot_ini();
    pot_set(inicio,0,0,final);
    pot_prt();
    return 0;
}



