#include "types.h"

extern u32 SaveData_GetTileFlagsAtPosition(s32, s32);
extern void Map_SetSavedTileHighBit(s32, s32);
extern void Map_ClearSavedTileHighBit(s32, s32);

void Map_ApplySavedTileHighBitState(void)
{
    u8 y = 0;
    u8 x0 = 0;
    goto cy;
by:
    {
        u8 x = x0;
        goto cx;
    bx:
        if (SaveData_GetTileFlagsAtPosition(x, y) & 0x80) {
            Map_SetSavedTileHighBit(x, y);
        } else {
            Map_ClearSavedTileHighBit(x, y);
        }
        x++;
    cx:
        if (x < 0x10) goto bx;
    }
    y++;
cy:
    if (y < 0x10) goto by;
}
