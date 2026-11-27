#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S gSndPlayers[];

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u32 fl;
    u8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
} P;

extern s32 Map_GetTileInfo(void *, u32, u32);
extern s32 Map_GetTileSurfaceConnectionFlags(P *, P *, s8, s8);

static inline s32 is2(P *p)
{
    return ((volatile P *)p)->b1 == 2;
}

s32 Map_AreWorldPositionsSurfaceConnected(s32 a, s32 b, s32 c, s32 d, P *p)
{
    P q1, q0;
    s16 x0 = a / 32;
    s16 y0 = b / 32;
    s16 x1 = c / 32;
    s16 y1 = d / 32;
    s16 dx, dy;
    if (x0 == x1 && y0 == y1) {
        return 1;
    }
    dx = x1 - x0;
    dy = y1 - y0;
    Map_GetTileInfo(&q0, (u8)x0, (u8)y0);
    Map_GetTileInfo(&q1, (u8)x1, (u8)y1);
    if (is2(p) != 0) {
        if (q0.fl & 2) {
            q0.b1 -= 1;
        }
        if (q1.fl & 2) {
            q1.b1 -= 1;
        }
    }
    return (Map_GetTileSurfaceConnectionFlags(&q1, &q0, dx, dy) & ~0xc000) != 0;
}
