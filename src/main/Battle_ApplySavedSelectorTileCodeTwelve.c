#include "types.h"
extern s32 SaveData_GetByteVariable(s32 variableIndex);
extern s32 Battle_GetTileForSavedSelector(s32 selector, u8 *tileXOut, u8 *tileYOut);
extern void SaveData_UpdateTileFlagRectangle(s32 tileFlagField, s32 setNotClear, s32 flagValue, s32 x0, s32 y0, s32 x1, s32 y1);
s32 Battle_ApplySavedSelectorTileCodeTwelve(void)
{
    u8 tileX, tileY;
    if (Battle_GetTileForSavedSelector(SaveData_GetByteVariable(0x173), &tileX, &tileY) == 0)
        return 0;
    SaveData_UpdateTileFlagRectangle(2, 0, 0, tileX, tileY, tileX, tileY);
    SaveData_UpdateTileFlagRectangle(2, 1, 0xc, tileX, tileY, tileX, tileY);
    return 1;
}
