#include "pacman.h"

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
