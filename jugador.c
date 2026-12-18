#include "pacman.h"

static inline void swpdir(Uchar* val,Uchar fd) {
    *val&=(~(8/fd));
    *val|=fd;
}

void pac_key() {
    //registra las teclas
    listen(NONE);
    Uchar direccion=personaje->direccion;
    if(inkey('i')) swpdir(&direccion,UP);
    else if(inkey('k')) swpdir(&direccion,DOWN); 
    if(inkey('j')) swpdir(&direccion,LEFT);
    else if(inkey('l')) swpdir(&direccion,RIGHT);
    if(inkey('Q')) flag|=FQUIT;
    personaje->direccion=direccion;
}

void pac_mov() {
    //movimiento del pacman a partir de las direcciones
    Posicion f=personaje->posicion;
    Uchar d=personaje->direccion;
    if(d & UP) f.y--;
    else if(d & DOWN) f.y++;
    if(d & LEFT) f.x--;
    else if(d & RIGHT) f.x++;
    if(!pos_equ(f,personaje->posicion) && per_can_mov(PACMAN,&f)) {
        personaje->posicion=f;
    }
    personaje->direccion=0;
}


