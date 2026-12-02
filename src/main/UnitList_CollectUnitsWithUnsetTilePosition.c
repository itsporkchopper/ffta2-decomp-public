#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern s32 UnitList_CollectUnits(s32 mode, s32 selectionArgument, u32 *out, s32 max);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern void MATH_QSort(u32 *base, s32 n, s32 size, void *cmp, s32 e);
extern s32 UnitList_ComparePresence(u32 *a, u32 *b);
#pragma opt_lifetimes off
s32 UnitList_CollectUnitsWithUnsetTilePosition(u32 *list, s32 cap)
{
    s32 unitCount;
    s32 i;
    u32 tileX;
    u32 tileY;
    u32 z;
    if (SaveData_GetSecondaryBlockThunk()->controlFlags.unitPresentationRecorded)
        return 0;
    unitCount = UnitList_CollectUnits(2, 0, list, cap);
    i = 0;
    z = 0;
    goto c1;
b1:
    tileX = (u8)Unit_GetBattleSlotProperty(list[i], 0x2e);
    tileY = (u8)Unit_GetBattleSlotProperty(list[i], 0x2f);
    if (tileX != 0xff && tileY != 0xff)
        list[i] = z;
    i++;
c1:
    if (i < unitCount) goto b1;
    i = 0;
    MATH_QSort(list, unitCount, 4, UnitList_ComparePresence, 0);
    goto c2;
b2:
    if (list[i] == 0) {
        unitCount = i;
        goto out;
    }
    i++;
c2:
    if (i < unitCount) goto b2;
out:
    return unitCount;
}
