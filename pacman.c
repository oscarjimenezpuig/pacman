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

void mapa_new() {
    //TODO Quizas seria mejor definir el mapa todo entero
    const Uchar FILS=(1+(LABH/2));
    const Uchar COLS=(1+(LABW/2));
    Uchar l=level%LABS;
    char* ca[]={    "##############",
                    "#O............",
                    "#.#####.#####.",
                    "#.#   #.#   #.",
                    "#.#####.#####.",
                    "#.............",
                    "#.###.####.##.",
                    "#.###.####.##.",
                    "#.............",
                    "##.#######.#ff",
                    "...........#ff",
                    "##.#######.###"
    };
    char** ini=NULL;
    switch(l) {
        case 0:
            ini=ca;
            break;
    }
    for(Uchar f=0;f<FILS;f++) {
        char* p=ini[f];
        Uchar c=0;
        while(*p!='\0') {
            mapa[c][f]=*p;
            if(f!=FILS-1) mapa[c][LABH-f-1]=*p;
            if(c!=COLS-1) mapa[LABW-c-1][f]=*p;
            if((f!=FILS-1) && (c!=COLS-1)) mapa[LABW-c-1][LABH-f-1]=*p;
            p++;
            c++;
        }
    }       
}

void mapa_shw() {
    INK=WHITE;
    for(Uchar f=0;f<LABH;f++) {
        for(Uchar c=0;c<LABW;c++) {
            char ch=mapa[c][f];
            ROW=f;
            COL=c;
            printc(ch);
        }
    }
}

void curse() {
    mapa_new();
    mapa_shw();
    listen(INPUT);
}
    
