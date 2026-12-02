#include "types.h"

extern u32 SaveData_GetTileFlagsAtPosition(s32, s32);
extern void Map_SetSavedTileHighBit(s32, s32);
extern void Map_ClearSavedTileHighBit(s32, s32);

void Map_ApplySavedTileHighBitState(void)
{
    u8 tileY = 0;
    u8 x0 = 0;
    goto cy;
by:
    {
        u8 tileX = x0;
        goto cx;
    bx:
        if (SaveData_GetTileFlagsAtPosition(tileX, tileY) & 0x80) {
            Map_SetSavedTileHighBit(tileX, tileY);
        } else {
            Map_ClearSavedTileHighBit(tileX, tileY);
        }
        tileX++;
    cx:
        if (tileX < 0x10) goto bx;
    }
    tileY++;
cy:
    if (tileY < 0x10) goto by;
}
