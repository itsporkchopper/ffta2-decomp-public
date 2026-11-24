#include "types.h"
void CARDi_SetRomOp(u32 a, u32 b) {
    vu8 *p;
    while (*(vu32 *)0x040001a4 & 0x80000000) {}
    p = (vu8 *)0x040001a1;
    p[0] = 0xc0;
    p[7] = a >> 24;
    p[8] = a >> 16;
    p[9] = a >> 8;
    p[10] = a;
    p[11] = b >> 24;
    p[12] = b >> 16;
    p[13] = b >> 8;
    p[14] = b;
}
