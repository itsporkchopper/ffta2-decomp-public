#include "types.h"
extern u32 *SaveData_GetSecondaryBlockThunk(void);
extern s32 UnitList_CollectUnits(s32 a, s32 b, u32 *c, s32 d);
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern void MATH_QSort(u32 *base, s32 n, s32 size, void *cmp, s32 e);
extern s32 UnitList_ComparePresence(u32 *a, u32 *b);
typedef struct { u32 pad : 8; u32 f : 1; } F;
#pragma opt_lifetimes off
s32 UnitList_CollectUnitsWithUnsetTilePosition(u32 *list, s32 cap)
{
    s32 n;
    s32 i;
    u32 x;
    u32 y;
    u32 z;
    if (((F *)SaveData_GetSecondaryBlockThunk())->f)
        return 0;
    n = UnitList_CollectUnits(2, 0, list, cap);
    i = 0;
    z = 0;
    goto c1;
b1:
    x = (u8)Unit_GetBattleSlotProperty(list[i], 0x2e);
    y = (u8)Unit_GetBattleSlotProperty(list[i], 0x2f);
    if (x != 0xff && y != 0xff)
        list[i] = z;
    i++;
c1:
    if (i < n) goto b1;
    i = 0;
    MATH_QSort(list, n, 4, UnitList_ComparePresence, 0);
    goto c2;
b2:
    if (list[i] == 0) {
        n = i;
        goto out;
    }
    i++;
c2:
    if (i < n) goto b2;
out:
    return n;
}
