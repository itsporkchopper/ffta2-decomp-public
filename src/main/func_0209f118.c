#include "types.h"
extern void Unit_ResolveSelector(s32 a);
extern void func_02098bf8(void);
s32 func_0209f118(u8 *self, u8 *cmd) {
    Unit_ResolveSelector(cmd[2]);
    func_02098bf8();
    return 0x10;
}
