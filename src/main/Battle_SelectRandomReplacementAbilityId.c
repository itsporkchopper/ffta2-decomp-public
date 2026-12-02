#include "types.h"
const u16 gBattleRandomReplacementAbilityIds[8] = { 322, 323, 324, 325, 326, 327, 328, 329 };
extern u32 Rand_NextU32(u32 a);
u16 Battle_SelectRandomReplacementAbilityId(void)
{
    return gBattleRandomReplacementAbilityIds[Rand_NextU32(0) & 7];
}
