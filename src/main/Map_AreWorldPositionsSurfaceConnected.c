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
    u8 b2;
    u8 b3;
    u32 tileFlags;
    u8 slopeHeightDelta;
    u8 b9;
    u8 ba;
    u8 bb;
} P;

extern s32 Map_GetTileInfo(void *, u32, u32);
extern s32 Map_GetTileSurfaceConnectionFlags(P *, P *, s8, s8);

static inline s32 is2(P *movementProfile)
{
    return ((volatile P *)movementProfile)->b1 == 2;
}

s32 Map_AreWorldPositionsSurfaceConnected(s32 firstWorldX, s32 firstWorldZ, s32 secondWorldX, s32 secondWorldZ, P *movementProfile)
{
    P secondTileInfo, firstTileInfo;
    s16 firstTileX = firstWorldX / 32;
    s16 firstTileY = firstWorldZ / 32;
    s16 secondTileX = secondWorldX / 32;
    s16 secondTileY = secondWorldZ / 32;
    s16 deltaTileX, deltaTileY;
    if (firstTileX == secondTileX && firstTileY == secondTileY) {
        return 1;
    }
    deltaTileX = secondTileX - firstTileX;
    deltaTileY = secondTileY - firstTileY;
    Map_GetTileInfo(&firstTileInfo, (u8)firstTileX, (u8)firstTileY);
    Map_GetTileInfo(&secondTileInfo, (u8)secondTileX, (u8)secondTileY);
    if (is2(movementProfile) != 0) {
        if (firstTileInfo.tileFlags & 2) {
            firstTileInfo.b1 -= 1;
        }
        if (secondTileInfo.tileFlags & 2) {
            secondTileInfo.b1 -= 1;
        }
    }
    return (Map_GetTileSurfaceConnectionFlags(&secondTileInfo, &firstTileInfo, deltaTileX, deltaTileY) & ~0xc000) != 0;
}
