#include "types.h"
extern const u16 data_0211a178[];
extern u32 Rand_NextU32(u32 a);
u16 Battle_SelectRandomReplacementAbilityId(void)
{
    return data_0211a178[Rand_NextU32(0) & 7];
}
