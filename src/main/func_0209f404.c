#include "types.h"
extern void Unit_ResolveSelector(s32 a);
extern void func_0206d598(void);
s32 func_0209f404(u8 *self, u8 *cmd) {
    Unit_ResolveSelector(cmd[2]);
    func_0206d598();
    return 0x10;
}
