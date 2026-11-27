#include "types.h"
extern void Unit_ResolveSelector(s32 a);
extern void Battle_SetCurrentUnitReadinessAboveOrderLeader(void);
s32 func_0209f404(u8 *self, u8 *cmd) {
    Unit_ResolveSelector(cmd[2]);
    Battle_SetCurrentUnitReadinessAboveOrderLeader();
    return 0x10;
}
