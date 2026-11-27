#include "types.h"
extern u32 Battle_GetContext(void);
extern u32 UnitActor_FindByUnit(u32 a, u32 b);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 BattleSlot_GetProperty(u32 a, u32 b);
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern u32 Battle_IsActorTileAllowedBySearchAndObjects(u32 a, u32 b, u32 c, u32 d);

u32 Battle_ClassifyUnitAiTileReachability(u32 *a, u32 b, u32 c)
{
    u32 r5, r4;
    r5 = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a[0]);
    r4 = BattleSlot_GetProperty(Unit_GetProperty(a[0], 1), 0x34);
    if (Battle_IsActorTileAllowedBySearchAndObjects(r5, b, c, 0xff) == 0) return 3;
    if (Battle_IsActorTileAllowedBySearchAndObjects(r5, b, c, (u16)r4) == 0) return 1;
    if (b == Unit_GetBattleSlotProperty(a[0], 0x2e)) {
        if (c == Unit_GetBattleSlotProperty(a[0], 0x2f)) return 2;
    }
    return 0;
}
