#include "types.h"

u16 Ability_GetInventoryItemId(s32 abilityId)
{
    if (abilityId >= 0xfb && abilityId <= 0x10d) {
        return abilityId + 0xa1;
    }
    if (abilityId >= 0x14 && abilityId <= 0x26) {
        return abilityId + 0x188;
    }
    if (abilityId >= 1 && abilityId <= 0x13) {
        return abilityId + 0x19b;
    }
    return 0;
}
