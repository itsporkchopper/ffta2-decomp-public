#include "types.h"
extern s32 func_0209179c(u8 a);
extern void func_02042460(s32 a, s32 b);
s32 func_0209f528(u8 *self, u8 *cmd) {
    s32 r = func_0209179c(cmd[2] != 0 ? 2 : 1);
    if (r != 0) {
        func_02042460(r, cmd[2]);
    }
    return 0x10;
}
