#include "types.h"
extern u32 Unit_GetBattleSlotProperty(u32 a, s32 b);
extern void *UnitActor_GetOrCreate(void *a, u32 b, s32 c, u32 d, s32 e);
void *UnitActor_GetOrCreateDefault(void *a, u32 b)
{
    return UnitActor_GetOrCreate(a, b, 0xff, Unit_GetBattleSlotProperty(b, 0x30) & 0xff, 0x104);
}
