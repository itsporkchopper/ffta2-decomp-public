#include "types.h"
extern const u16 gBattleRandomReplacementAbilityIds[];
extern u32 Rand_NextU32(u32 a);
u16 Battle_SelectRandomReplacementAbilityId(void)
{
    return gBattleRandomReplacementAbilityIds[Rand_NextU32(0) & 7];
}
