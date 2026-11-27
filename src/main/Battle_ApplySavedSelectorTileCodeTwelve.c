#include "types.h"
extern s32 SaveData_GetByteVariable(s32 a);
extern s32 Battle_GetTileForSavedSelector(s32 v, u8 *a, u8 *b);
extern void SaveData_UpdateTileFlagRectangle(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
s32 Battle_ApplySavedSelectorTileCodeTwelve(void)
{
    u8 y, x;
    if (Battle_GetTileForSavedSelector(SaveData_GetByteVariable(0x173), &y, &x) == 0)
        return 0;
    SaveData_UpdateTileFlagRectangle(2, 0, 0, y, x, y, x);
    SaveData_UpdateTileFlagRectangle(2, 1, 0xc, y, x, y, x);
    return 1;
}
