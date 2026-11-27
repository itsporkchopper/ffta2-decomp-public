#include "types.h"
extern void Unit_ResolveSelector(s32 a);
extern void Unit_ResetTypeAndBaseProperties(void);
s32 EventScript_OpResetUnitTypeAndBaseProperties(u8 *self, u8 *cmd) {
    Unit_ResolveSelector(cmd[2]);
    Unit_ResetTypeAndBaseProperties();
    return 0x10;
}
