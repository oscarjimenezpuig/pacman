#include <stddef.h>

#include "pacman.h"

//Posicion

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

// Camino

#include <stdio.h> //dbg

Camino camino;

static void cam_clr() {
    //se limpia el camino
    for(Uchar f=0;f<LABH;f++) {
        for(Uchar c=0;c<LABW;c++) {
            camino.nodo[c][f]=NULNOD;
        }
    }
    camino.paso=LABH*LABW;
    camino.dir=0;
}

static Nodo cam_nod_get(Posicion p) {
    if(p.x>=0 && p.x<LABW && p.y>=0 && p.y<LABH) return camino.nodo[p.x][p.y];
    return NULNOD;
}

static Uchar cam_nod_set(Posicion p,Nodo n) {
    if(p.x>=0 && p.x<LABW && p.y>=0 && p.y<LABH) {
        camino.nodo[p.x][p.y]=n;
        return 1;
    }
    return 0;
}

static void nod_prt(Posicion p) {
    Nodo n=cam_nod_get(p);
    printf("(%i,%i) -> dir=%i cdir=%i paso=%i\n",p.x,p.y,n.direcciones,n.ultima,n.paso);
}

//continuar con el tema del camino aqui

static Uchar nod_is_nul(Nodo n) {
    //dice si un nodo es nulo
    return n.direcciones==0 && n.ultima==0 && n.paso==0;
}

static void nodo_erase(Posicion p) {
    Nodo npa=camino[p.x][p.y];
    if(!nod_is_nul(npa)) {
        Uchar dir=npa.ultima;
        camino[p.x][p.y]=NULNOD;
        Posicion n=pos_dir(p,dir);
        Nodo* nnn=&(camino[n.x][n.y]);
        if(dir) {
            Uchar cdir=8/dir;
            nnn->direcciones &=(~cdir);
        }
        if(nnn->direcciones==0) nodo_erase(n);
    }
}

static Uchar nodo_new(Posicion p,Uchar dir,Uchar paso) {
    Nodo n=NULNOD;
    Nodo npa=camino[p.x][p.y];
    if(nod_is_nul(npa) || npa.paso>paso) {
        n.ultima=(dir==0)?0:8/dir;
        n.paso=paso;
        for(Uchar d=UP;d<=DOWN;d=d<<1) {
            if(d!=n.ultima) {
                Posicion f=pos_dir(p,d);
                if(f.x>=0 && f.x<LABW && f.y>=0 && f.y<LABH) {
                    Localizacion l=mapa[f.x][f.y];
                    if(l.pared==0) n.direcciones|=d;
                    printf("De %i,%i dir=%i pos=%i,%i pared=%i\n",p.x,p.y,d,f.x,f.y,l.pared);//dbg
                }
            }
        }
        if(!nod_is_nul(npa)) {
            nodo_erase(p);
        }
        camino[p.x][p.y]=n;
        printf("Nuevo ");nod_prt(p);//dbg
        return 1;
    }
    return 0;
}

static void cam_itr(Posicion a,Posicion l) {
    if(!pos_equ(a,l)) {
        Nodo na=camino[a.x][a.y];
        if(na.direcciones==0) nodo_erase(a);
        else {
            for(Uchar dir=UP;dir<=DOWN;dir=dir<<1) {
                if(dir & na.direcciones) {
                    Posicion np=pos_dir(a,dir);
                    if(nodo_new(np,dir,na.paso+1)) cam_itr(np,l);
                }
            }
        }
    }
}   

static Uchar cam_new(Posicion s,Posicion l) {
    //funcion que te devueleve la direccion que ha de seguir
    cam_nul();
    nodo_new(s,0,0);
    cam_itr(s,l);
    Nodo ns=camino[s.x][s.y];
    for(Uchar dir=UP;dir<=DOWN;dir=dir<<1) {
        if(ns.direcciones & dir) {
            Posicion p=pos_dir(s,dir);
            Localizacion l=mapa[p.x][p.y];
            if(l.hay_personaje && !pos_equ(personaje[PACMAN].posicion,p)) {
                return dir;
            }
        }
    }
    return NONE;
}

static void cam_prt(Posicion s,Posicion l) {
    //impresion del camino (debug)
    for(Uchar f=0;f<LABH;f++) {
        for(Uchar c=0;c<LABW;c++) {
            if(f==s.y && c==s.x) printf("S");
            else if(f==l.y && c==l.x) printf("L");
            else {
                Nodo n=camino[c][f];
                Localizacion l=mapa[c][f];
                if(l.pared) {
                    printf("#");
                } else if(!nod_is_nul(n)) {
                    printf("*");
                } else printf(" ");
            }
        }
        printf("\n");
    }
}
    

//Personajes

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

static Uchar per_can_mov(Uchar numper,Posicion* f) {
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

static inline void swpdir(Uchar* val,Uchar fd) {
    *val&=(~(8/fd));
    *val|=fd;
}

static void pac_key() {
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

static void pac_mov() {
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

//static Uchar fnd_dir(Posicion s,Posicion l) {
    //obtiene la direccion 
//}

//static void bli_mov() {
    //movimiento de blinki
//}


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

void fan_mie() {
    static Ushort tick=0;
    if(flag & FMIEDO) {
        if(tick==MIETICK) {
            for(Uchar k=BLINKY;k<=CLYDE;k++) {
                (personaje+k)->estado=NORMAL;
            }
            flag&=(~FMIEDO);
            tick=0;
            fanpun=0;
        } else tick++;
    }
}

void curse() {
    map_new();
    per_new();
    while(!(flag & FQUIT)) {
        map_shw();
        fan_mie();
        per_shw();
        per_mov();
        pause(0.01);
        cls();
    }
}

//debug

int main() {
    map_new();
    Posicion i={1,1};
    Posicion f={2,2};
    cam_new(i,f);
    cam_prt(i,f);
}

    
