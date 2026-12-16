#include "curse.h"

//CONSTANTES

//dimension de los laberintos
#define LABW 27
#define LABH 21

//caracteres de los laberintos
#define LNAD ' ' //nada
#define LPUN '.' //punto
#define LBOL 'O' //bola
#define LPAR '#' //pared
#define LFAN 'g' //casa fantasma
#define LPAC 'p' //casa pacman
#define LFRU 'f' //casa fruta

//tiempo de duracion de bola (en segundos)
#define TBOL 5.0 //inicial
#define VBOL -0.5 //variacion por nivel
#define MBOL 2 //minimo

//relacion de la velocidad de fantasmas respecto a pacman (vp/vf)
#define RVPC 4 //el pacman se movera cada cuatro turnos
#define RVPF 8 //los fantasmas se moveran cada 8 turnos
#define VVPF -1 //variacion
#define MVPF 2B //minimo

//numero de laberintos
#define LABS 1

//personajes: posiciones en el array
#define PACMAN 0 //pacman
#define BLINKY 1 //rojo: persigue a pacman
#define PINKY 2  //magenta: anpunta a la posicion siguiente que ocupara pacman
#define INKY 3 //cyan: calcula dos posiciones por delante de pacman, calcula el vector de blinky a esa posicion, duplica el vector y esa es la posicion
#define CLYDE 4 //verde: cuando la distancia de pacman es superior a 8 lo persigue, si no va siempre a la esquina inferior derecha

#define PERSONAJES (CLYDE+1) //numero total de personajes

//valor nulo
#define NULO 0

//direcciones
#define UP 1
#define DOWN 8
#define LEFT 2
#define RIGHT 4

//estados del fantasma
#define INACTIVO 0 //el fantasma no esta activo
#define NORMAL 1 //pacman/fantasma normal
#define MIEDOSO 2 //el fantasma esta en estado de miedo (azul)
#define MUERTO 3 //pafantasma ha sido muerto (dos ojos blancos)

//puntuacion
#define PUNTO 10
#define BOLA 50
#define FANTASMA 200 //el primer fantasma de la pildora

//banderas
#define FQUIT 1 //bandera del quit
#define FMIEDO 2 //bandera que indica que los fantasmas estan en estado miedoso

//miedo fantasmas
#define MIETICK 1000 //numero de ticks que los fantasmas estan en miedo

//nodo nulo
#define NULNOD (Nodo){{0,0},0}

//TIPOS_pacman

typedef unsigned char Uchar;
typedef signed char Schar;
typedef unsigned short Ushort;

typedef struct{
    Schar x,y;
} Posicion;

typedef struct {
    struct {
        Uchar estado : 2;
        Uchar direccion : 4;
    };
    Posicion posicion;
} Personaje;

typedef struct {
    Uchar pared : 1;
    Uchar punto : 1;
    Uchar bola : 1;
    Uchar casa_fantasma : 1;
    Uchar casa_pacman : 1;
    Uchar casa_fruta : 1;
    Uchar hay_fruta : 1;
    Uchar hay_personaje : 1;
} Localizacion;

typedef Localizacion Mapa[LABW][LABH];

typedef struct {
    struct {
        Uchar direcciones : 4; //direcciones posibles
        Uchar ultima : 4; //direccion prohibida
    };
    Ushort paso;
} Nodo;

typedef struct {
    Nodo nodo[LABW][LABH];
    Ushort paso;
    Uchar dir;
} Camino;

//Variables

extern Personaje personaje[PERSONAJES]; //guarda todos los personajes
extern Ushort score;
extern Ushort high_score;
extern Uchar level; //maximo nivel 255
extern Mapa mapa; //mapa actual
extern Ushort comida; //contaje de todos los puntos que hay
extern Uchar fanvel; //velocidad de los fantasmas
extern Ushort fanpun; //puntuacion del fantasma
extern Uchar flag; //banderas
extern Camino camino; //camino

//FUNCIONES

//Posicion

Posicion pos_dir(const Posicion p,const Uchar d);
//nueva posicion a partir de la direccion

Uchar dir_pos(Posicion d,Posicion o);
//a partir del destino y del origen obtenemos la direccion

Uchar pos_equ(Posicion a,Posicion b);
//igualdad de posicion
Ushort pos_dis(Posicion a,Posicion b);
//distancia Manhattan entre dos posiciones

// Mapa

void map_new();
//se define el mapa a partir del nivel

void map_shw();
//muestra el mapa por pantalla

// Personajes

void per_new();
//definicion de todos los personajes

void per_shw();
//se muestran los personajes

void fan_mie();
//mira si los fantasmas estan o no en estado de miedo



