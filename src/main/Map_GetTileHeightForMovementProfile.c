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
    u8 tileInfoValid;
    u8 b1;
    u8 pad[2];
    u32 tileFlags;
    u8 slopeHeightDelta;
} P;

static inline s32 is2(P *movementProfile)
{
    return ((volatile P *)movementProfile)->b1 == 2;
}

s32 Map_GetTileHeightForMovementProfile(P *movementProfile, P *tileInfo)
{
    s32 height = tileInfo->b1;
    if (is2(movementProfile) != 0 && (tileInfo->tileFlags & 2)) {
        height -= 1;
    }
    height <<= 4;
    if (tileInfo->tileFlags & 0x40) {
        height -= (tileInfo->slopeHeightDelta << 4) >> 1;
    }
    return height;
}
