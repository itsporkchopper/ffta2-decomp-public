#include "types.h"
typedef struct { s32 y; s32 m; s32 d; } Date;
s32 func_0200f20c(Date *dt) {
    s32 m = dt->m - 2;
    s32 y = dt->y + 2000;
    s32 c;
    s32 yy;
    s32 w;
    if (m < 1) {
        y--;
    }
    c = y / 100;
    yy = y % 100;
    if (m < 1) {
        m += 12;
    }
    w = dt->d + (m * 26 - 2) / 10 + yy + yy / 4 + c / 4 + c * 5;
    return w % 7;
}
