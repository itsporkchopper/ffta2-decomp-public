#include "types.h"
extern void func_02093bb8(void);
extern void func_02091b40(void);
s32 func_0209f5ec(u8 *self, u8 *cmd) {
    if ((u16)(cmd[2] | (cmd[3] << 8)) == 0) {
        func_02093bb8();
    }
    func_02091b40();
    return 0x10;
}
