#include "types.h"
extern s32 Unit_ResolveSelector(s32 a);
s32 func_0209f8f0(u8 *self, u8 *cmd) {
    *(s32 *)(self + 8) = Unit_ResolveSelector(cmd[2]);
    return 0x1c;
}
