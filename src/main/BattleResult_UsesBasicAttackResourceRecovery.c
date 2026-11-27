#include "types.h"
extern s32 ItemData_UsesBasicAttackResourceRecovery(u32 a);
s32 BattleResult_UsesBasicAttackResourceRecovery(u32 a, u32 b)
{
    if (a == 0x31f) {
        if (ItemData_UsesBasicAttackResourceRecovery(b) != 0) {
            goto yes;
        }
    }
    return 0;
yes:
    return 1;
}
