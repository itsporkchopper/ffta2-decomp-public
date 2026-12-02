#include "types.h"

typedef void (*TileCoordinateFlagFunction)(s32, s32);
typedef void (*TileValueFlagFunction)(s32, s32, s32);
extern void SaveData_SetTileFlagHighBit(s32, s32);
extern void SaveData_ClearTileFlagHighBit(s32, s32);
extern void SaveData_SetTileLowFlagBits(s32, s32, s32);
extern void SaveData_ClearTileLowFlagBits(s32, s32);
extern void SaveData_SetTileFlagCode(s32, s32, s32);
extern void SaveData_ClearTileFlagCode(s32, s32);
extern void Map_ApplySavedTileHighBitState(void);

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void SaveData_UpdateTileFlagRectangle(s32 tileFlagField, s32 setNotClear, s32 flagValue, u32 x0, u32 y0, u32 x1, u32 y1)
{
    u32 x;
    u32 y;
    TileCoordinateFlagFunction coordinateFlagFunction = 0;
    TileValueFlagFunction valueFlagFunction = 0;
    s32 applyHighBitState = 0;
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
    switch (tileFlagField) {
    case 0:
        if (setNotClear != 0) {
            coordinateFlagFunction = SaveData_SetTileFlagHighBit;
            applyHighBitState = 1;
        } else {
            applyHighBitState = 1;
            coordinateFlagFunction = SaveData_ClearTileFlagHighBit;
        }
        break;
    case 1:
        if (setNotClear != 0) {
            valueFlagFunction = SaveData_SetTileLowFlagBits;
        } else {
            coordinateFlagFunction = SaveData_ClearTileLowFlagBits;
        }
        break;
    case 2:
        if (setNotClear != 0) {
            valueFlagFunction = SaveData_SetTileFlagCode;
        } else {
            coordinateFlagFunction = SaveData_ClearTileFlagCode;
        }
        break;
    }
    y = y0;
    goto cy;
by:
    x = x0;
    goto cx;
bx:
    if (coordinateFlagFunction != 0) {
        coordinateFlagFunction(x, y);
    }
    if (valueFlagFunction != 0) {
        valueFlagFunction(flagValue, x, y);
    }
    x = (x + 1) & 0xff;
cx:
    if (x <= x1) goto bx;
    y = (y + 1) & 0xff;
cy:
    if (y <= y1) goto by;
    if (applyHighBitState != 0) {
        Map_ApplySavedTileHighBitState();
    }
}
