#include "types.h"

extern u32 *gBattleCurrentUnitAiRuntime;
extern s32 Unit_GetBattleSlotProperty(u32 a, s32 b);
extern s32 abs(s32 a);

s32 UnitSort_CompareTileDistanceToReferenceUnit(u32 *pa, u32 *pb)
{
    u32 a = *pa;
    u32 b = *pb;
    u32 *c = gBattleCurrentUnitAiRuntime;
    s32 x = abs(Unit_GetBattleSlotProperty(a, 0x2e) - Unit_GetBattleSlotProperty(*c, 0x2e));
    s32 sa = x + abs(Unit_GetBattleSlotProperty(a, 0x2f) - Unit_GetBattleSlotProperty(*c, 0x2f));
    s32 y = abs(Unit_GetBattleSlotProperty(b, 0x2e) - Unit_GetBattleSlotProperty(*c, 0x2e));
    s32 sb = y + abs(Unit_GetBattleSlotProperty(b, 0x2f) - Unit_GetBattleSlotProperty(*c, 0x2f));
    if (sa < sb) return -1;
    if (sa > sb) return 1;
    return 0;
}
