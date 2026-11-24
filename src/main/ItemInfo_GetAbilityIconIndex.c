#include "types.h"

u32 ItemInfo_GetAbilityIconIndex(u32 abilityId)
{
    if (abilityId >= 1 && abilityId <= 0x335) return 1;
    if (abilityId >= 0x336 && abilityId <= 0x336 + 0x1c) return 2;
    if (abilityId >= 0x353 && abilityId <= 0x353 + 0x27) return 3;
    return 0;
}
