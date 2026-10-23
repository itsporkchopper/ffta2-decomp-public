#include "types.h"
extern void *func_02094160(s32 a);
extern void func_02094d6c(void *p, s32 f);
s32 func_0209fb40(u8 *self, u8 *cmd) {
    func_02094d6c(func_02094160(cmd[2]), cmd[3] != 0);
    return 0x10;
}
