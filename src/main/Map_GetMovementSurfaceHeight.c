#include "types.h"
#include "map_projection.h"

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
    u8 derivedProperty49;
    u8 pad[2];
    u32 fl;
    u8 b8;
} P;

extern s32 Map_GetTileInfo(void *, u32, u32);

static inline s32 is2(P *movementProfile)
{
    return ((volatile P *)movementProfile)->derivedProperty49 == 2;
}

s32 Map_GetMovementSurfaceHeight(s32 worldX, s32 worldZ, P *movementProfile)
{
    struct {
        u32 a;
        u32 tileFlags;
        u32 c;
    } tileInfo;
    s16 surfaceHeight = Map_GetSurfaceHeightAtWorldPosition(worldX, worldZ);
    if (movementProfile == 0) {
        return surfaceHeight;
    }
    if (is2(movementProfile) == 0) {
        return surfaceHeight;
    }
    if (Map_GetTileInfo(&tileInfo, (u8)(worldX / 32), (u8)(worldZ / 32)) == 0) {
        return surfaceHeight;
    }
    if (tileInfo.tileFlags & 4) {
        return surfaceHeight;
    }
    if (!(tileInfo.tileFlags & 2)) { return surfaceHeight; }
    surfaceHeight -= 16;
    return surfaceHeight;
}
