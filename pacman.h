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
#define LFAN 'f' //fantasma

//tiempo de duracion de bola (en segundos)
#define TBOL 5.0 //inicial
#define VBOL -0.5 //variacion por nivel
#define MBOL 2 //minimo

//relacion de la velocidad de fantasmas respecto a pacman (vp/vf)
#define RVPF 2.0 //inicial
#define VVPF 0.1 //variacion
#define MVPF 0.5 //minimo

//numero de laberintos
#define LABS 1

//personajes: posicones en el array
#define PACMAN 0 //pacman
#define BLINKY 1 //rojo: persigue a pacman
#define PINKY 2  //rosa: anpunta a la posicion siguiente que ocupara pacman
#define INKY 3 //cyan: calcula dos posiciones por delante de pacman, calcula el vector de blinky a esa posicion, duplica el vector y esa es la posicion
#define CLYDE 4 //naranja: cuando la distancia de pacman es superior a 8 lo persigue, si no va siempre a la esquina inferior derecha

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
#define NORMAL 1 //fantasma normal
#define MIEDOSO 2 //el fantasma esta en estado de miedo
#define MUERTO 3 //el fantasma ha sido muerto

//TIPOS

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

typedef char Mapa[LABW][LABH];

//Variables

extern Personaje personaje[PERSONAJES]; //guarda todos los personajes
extern Ushort score;
extern Ushort high_score;
extern Uchar level; //maximo nivel 255
extern Mapa mapa; //mapa actual

//FUNCIONES

//Posicion

Posicion pos_dir(const Posicion p,const Uchar d);
//nueva posicion a partir de la direccion

Uchar dir_pos(Posicion d,Posicion o);
//a partir del destino y del origen obtenemos la direccion

Uchar pos_equ(Posicion a,Posicion b);
//igualdad de posiciones

// Mapa

void mapa_new();
//se define el mapa a partir del nivel

void mapa_show();
//muestra el mapa por pantalla



