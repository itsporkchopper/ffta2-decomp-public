#include "types.h"

extern u32 SaveData_GetTileFlagsAtPosition(s32, s32);
extern void func_02090424(s32, s32);
extern void func_0209046c(s32, s32);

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
            func_02090424(x, y);
        } else {
            func_0209046c(x, y);
        }
        x++;
    cx:
        if (x < 0x10) goto bx;
    }
    y++;
cy:
    if (y < 0x10) goto by;
}
