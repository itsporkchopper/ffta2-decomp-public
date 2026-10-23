#include "types.h"
extern s32 func_02091b04(void);
s32 func_0209f9a4(u8 *self, u8 *cmd) {
    if (cmd[2] != 0) {
        if (func_02091b04() != 0) {
            *(s32 *)(self + 8) = 0x800;
        } else {
            *(s32 *)(self + 8) = 0x40000;
        }
    } else {
        *(s32 *)(self + 8) = 0x800;
    }
    return 0x2c;
}
