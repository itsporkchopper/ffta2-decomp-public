#include "types.h"

extern u32 EventScript_GetEntryDataHeaderValue(s32 headerValueSelector);
extern s32 Battle_FindUnitAtTile(u32 tileX, u32 tileY);
extern s32 Map_IsTileCellValid(u32 tileX, u32 tileY);
extern u32 Map_GetMaskedTileFlags(u32 tileX, u32 tileY);


s32 Battle_ReadAndValidatePlacementTile(s32 headerFieldIndex, u8 *tileXOut, u8 *tileYOut)
{
    s32 packedTile;
    u8 tileX;
    u8 tileY;
    u32 tileFlags;

    if (headerFieldIndex < 4) {
        headerFieldIndex = 4;
    } else if (headerFieldIndex > 7) {
        headerFieldIndex = 7;
    }
    packedTile = (u16)EventScript_GetEntryDataHeaderValue(headerFieldIndex);
    tileY = (s32)packedTile >> 8;
    tileX = packedTile;
    if (tileXOut != 0) {
        *tileXOut = tileX;
    }
    if (tileYOut != 0) {
        *tileYOut = tileY;
    }

    if (tileX == 0xff || tileY == 0xff) {
        return 0;
    }
    if (Battle_FindUnitAtTile(tileX, tileY) != 0) {
        return 0;
    }
    if (Map_IsTileCellValid(tileX, tileY) == 0) {
        return 0;
    }
    tileFlags = Map_GetMaskedTileFlags(tileX, tileY);
    if ((tileFlags & 8) != 0 || (tileFlags & 4) != 0 || (tileFlags & 2) != 0 || (tileFlags & 0x200) != 0) {
        return 0;
    }
    return 1;
}
