#include "types.h"
typedef struct { u32 a; u16 f : 16; u32 b; } X;
typedef struct { u32 f0; u16 h4; u16 f2; } Dummy;
typedef struct { u16 h0; u16 b0 : 2; u16 f2 : 1; u16 f3 : 1; u16 f4 : 1; u16 f5 : 1; u16 rest : 10; u32 w; } C;
typedef struct { u8 pad[0xf4]; void *f; } S;
extern S *gMapControl;
extern C *Map_GetCell(void *, u32, u32);
extern void Map_ProjectTilePositionVector(void *, void *);
typedef struct { u8 x, c, y, pad; s16 o[4]; } L;
s16 Map_CalculateFlaggedNeighborDepthOffset(s32 a, s32 b, s32 c, u32 m, u8 *out)
{
    L l;
    C *p;
    s32 a1, a2, b2;
    *out = 0;
    p = Map_GetCell(gMapControl->f, b, c);
    if (p == 0) return 0;
    a1 = 0;
    a2 = 0;
    if (m & 1) {
        if (p->f2) { a2 = 1; a1 = a2; }
    }
    if (m & 2) {
        if (p->f3) a2 = 1;
    }
    b2 = 0;
    if (m & 1) {
        if (p->f4) { b2 = 1; a1 = b2; }
    }
    if (m & 2) {
        if (p->f5) b2 = 1;
    }
    if (a2 == 0 && b2 == 0) return 0;
    l.x = b;
    l.y = c;
    if (a1 != 0) {
        l.y = (c & 0xff) + 1;
    } else {
        l.x = (b & 0xff) + 1;
    }
    l.c = *(u8 *)Map_GetCell(gMapControl->f, l.x, l.y);
    Map_ProjectTilePositionVector(l.o, &l);
    l.o[2] -= 0x18;
    if (a2 != 0) {
        l.o[2] -= 0xe;
        *out = 1;
    } else {
        l.o[2] += 7;
        *out = 2;
    }
    return l.o[2] - a;
}
