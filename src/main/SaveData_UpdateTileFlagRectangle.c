#include "types.h"

typedef void (*F2)(s32, s32);
typedef void (*F3)(s32, s32, s32);
extern void SaveData_SetTileFlagHighBit(s32, s32);
extern void SaveData_ClearTileFlagHighBit(s32, s32);
extern void SaveData_SetTileLowFlagBits(s32, s32, s32);
extern void SaveData_ClearTileLowFlagBits(s32, s32);
extern void SaveData_SetTileFlagCode(s32, s32, s32);
extern void SaveData_ClearTileFlagCode(s32, s32);
extern void Map_ApplySavedTileHighBitState(void);

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void SaveData_UpdateTileFlagRectangle(s32 a, s32 b, s32 c, u32 x0, u32 y0, u32 x1, u32 y1)
{
    u32 x;
    u32 y;
    F2 f2 = 0;
    F3 f3 = 0;
    s32 flag = 0;
    if (x0 > x1) {
        x = x0;
        x0 = x1;
        x1 = x;
    }
    if (y0 > y1) {
        y = y0;
        y0 = y1;
        y1 = y;
    }
    switch (a) {
    case 0:
        if (b != 0) {
            f2 = SaveData_SetTileFlagHighBit;
            flag = 1;
        } else {
            flag = 1;
            f2 = SaveData_ClearTileFlagHighBit;
        }
        break;
    case 1:
        if (b != 0) {
            f3 = SaveData_SetTileLowFlagBits;
        } else {
            f2 = SaveData_ClearTileLowFlagBits;
        }
        break;
    case 2:
        if (b != 0) {
            f3 = SaveData_SetTileFlagCode;
        } else {
            f2 = SaveData_ClearTileFlagCode;
        }
        break;
    }
    y = y0;
    goto cy;
by:
    x = x0;
    goto cx;
bx:
    if (f2 != 0) {
        f2(x, y);
    }
    if (f3 != 0) {
        f3(c, x, y);
    }
    x = (x + 1) & 0xff;
cx:
    if (x <= x1) goto bx;
    y = (y + 1) & 0xff;
cy:
    if (y <= y1) goto by;
    if (flag != 0) {
        Map_ApplySavedTileHighBitState();
    }
}
