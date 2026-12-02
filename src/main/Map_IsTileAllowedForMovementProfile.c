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
    u32 c;
} P;

extern s32 Map_GetTileInfo(void *, u32, u32);

s32 Map_IsTileAllowedForMovementProfile(P *movementProfile, s32 x, s32 y)
{
    P tileInfo;
    u32 tileFlags;
    if (x < 0 || y < 0) {
        return 0;
    }
    if (Map_GetTileInfo(&tileInfo, (u8)x, (u8)y) == 0) {
        return 0;
    }
    tileFlags = tileInfo.tileFlags;
    if (tileFlags & 0x2000000d) {
        return 0;
    }
    switch (movementProfile->b1) {
    case 3:
        if (tileFlags & 0x200) {
            return 0;
        }
        break;
    case 2:
        if (tileFlags & 0x210) {
            return 0;
        }
        break;
    case 4:
        break;
    default:
        if (tileFlags & 0x212) {
            return 0;
        }
        break;
    }
    return 1;
}
