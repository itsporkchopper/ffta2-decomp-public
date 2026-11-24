#include "types.h"
extern u32 Unit_GetBattleSlotProperty(void *a, s32 b);
void UnitActor_GetBattleSlotPosition(u8 *o, u8 *a, u8 *b)
{
    *a = Unit_GetBattleSlotProperty(*(void **)(o + 0xc), 0x2e);
    *b = Unit_GetBattleSlotProperty(*(void **)(o + 0xc), 0x2f);
}
