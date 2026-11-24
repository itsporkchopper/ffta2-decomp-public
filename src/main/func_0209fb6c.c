#include "types.h"
extern s32 func_020ba3b4(s32 a, s32 b, s32 c, s32 d);
extern void SaveData_SetByteVariable(u32 a, u32 b);
s32 func_0209fb6c(u8 *self, u8 *cmd) {
    u32 v = (u16)(cmd[2] | (cmd[3] << 8));
    SaveData_SetByteVariable(v, func_020ba3b4(1, 1, 1, 1) & 0xff);
    return 0x10;
}
