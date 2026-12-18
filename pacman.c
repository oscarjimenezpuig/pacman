#include "pacman.h"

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
