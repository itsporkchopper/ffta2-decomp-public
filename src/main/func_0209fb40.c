#include "types.h"
extern void *Unit_ResolveSelector(s32 a);
extern void func_02094d6c(void *p, s32 f);
s32 func_0209fb40(u8 *self, u8 *cmd) {
    func_02094d6c(Unit_ResolveSelector(cmd[2]), cmd[3] != 0);
    return 0x10;
}
