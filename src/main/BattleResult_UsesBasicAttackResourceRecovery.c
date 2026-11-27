#include "types.h"
extern s32 ItemData_UsesBasicAttackResourceRecovery(u32 itemId);
s32 BattleResult_UsesBasicAttackResourceRecovery(u32 abilityId, u32 weaponItemId)
{
    if (abilityId == 0x31f) {
        if (ItemData_UsesBasicAttackResourceRecovery(weaponItemId) != 0) {
            goto yes;
        }
    }
    return 0;
yes:
    return 1;
}
