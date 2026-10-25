#include "types.h"
#pragma opt_strength_reduction off


typedef struct { s16 x, y, w, h; } R;
typedef struct { u8 pad[0xf4]; s32 lx; s32 ly; u8 pad2[0x83a0 - 0xfc]; R r[21]; } G;
extern G *data_ov003_0213f0a0;
extern u32 func_020cad30(u32 i);

void func_ov003_02134c18(s32 *o0, s32 *o1, s32 *o2, s32 *o3)
{
    u32 i;
    s32 minX, maxX, minY, maxY;
    G *g;
    s32 lx, ly;

    s32 zero = 0;
    maxX = 0x80000001;
    minX = maxX - 2;
    *o0 = zero;
    *o1 = zero;
    *o2 = zero;
    *o3 = zero;
    maxY = maxX;
    minY = minX;
    i = 1;
    goto test;
body:
    {
        if (func_020cad30(i) == 1) {
            R *r = &data_ov003_0213f0a0->r[i];
            s32 x = r->x;
            s32 xe = x + r->w;
            s32 y;
            s32 ye;
            if (maxX < xe) maxX = xe;
            if (minX > x) minX = x;
            y = r->y;
            ye = y + r->h;
            if (maxY < ye) maxY = ye;
            if (minY > y) minY = y;
        }
    }
    i++;
test:
    if (i < 0x15) goto body;
    if (maxY == 0x80000001 || maxX == 0x80000001) return;
    if (minY == 0x7fffffff || minX == 0x7fffffff) return;
    g = data_ov003_0213f0a0;
    minX -= 0x30;
    if (minX < 0) minX = 0;
    lx = g->lx;
    if (minX > lx) minX = lx;
    maxX -= 0xd0;
    if (maxX < minX) maxX = minX;
    if (maxX > lx) maxX = lx;
    minY -= 0x30;
    ly = g->ly;
    if (minY < 0) minY = 0;
    if (minY > ly) minY = ly;
    maxY -= 0x80;
    if (maxY < minY) maxY = minY;
    if (maxY > ly) maxY = ly;
    *o0 = minX << 12;
    *o1 = maxX << 12;
    *o2 = minY << 12;
    *o3 = maxY << 12;
}
