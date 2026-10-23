#include "types.h"
extern void func_020cad48(s32 a);
s32 func_0209fa30(u8 *self, u8 *cmd) {
    func_020cad48(cmd[2]);
    return 0x29;
}
