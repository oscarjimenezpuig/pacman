#include "pacman.h"

Posicion pos_dir(const Posicion p,const Uchar d) {
    Posicion cp=p;
    Uchar dir=d;
    for(Uchar cd=UP;cd<=DOWN && dir;cd=cd<<1) {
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

static inline Uchar ABS(Schar a) {
    return (a>0)?a:-a;
}

Ushort pos_dis(Posicion a,Posicion b) {
    return ABS(a.x-b.x)+ABS(a.y-b.y);
}



