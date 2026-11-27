#include "types.h"
extern u32 *Battle_GetUnitTable(void);
extern s32 Unit_IsStateFlagOneClear(u32 o);
extern u8 *Unit_GetProperty(u32 o, s32 k);
extern s32 Unit_FootprintContainsTile(u32 a, u32 b, u32 c, u32 d, u32 e);
u32 Battle_FindUnitCoveringTile(u32 x, u32 y, s32 chk)
{
    u32 *units = Battle_GetUnitTable();
    s32 i = 0;
    goto cond;
body:
    if (units[i] != 0) {
        if (chk == 0 || Unit_IsStateFlagOneClear(units[i]) != 0) {
            u8 *battleSlot = Unit_GetProperty(units[i], 1);
            if (Unit_FootprintContainsTile(units[i], battleSlot[8], battleSlot[9], x, y)) return units[i];
        }
    }
    i++;
cond:
    if (i < 0x12) goto body;
    return 0;
}
