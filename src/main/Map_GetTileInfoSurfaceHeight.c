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
    u8 pad[2];
    u32 fl;
    u8 b8;
} P;

s32 Map_GetTileInfoSurfaceHeight(P *p)
{
    if ((p->fl & 0x40) == 0) {
        return p->b1 << 4;
    }
    return (p->b1 << 4) - ((p->b8 << 4) >> 1);
}
