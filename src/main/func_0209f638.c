#include "types.h"
extern u32 func_020d0c50(u32 a);
extern u8 *func_020ba268(u32 a, u32 b);
extern s32 func_020b4e18(u8 *p, s32 a);
extern void func_02097628(s32 a, u32 b);
s32 func_0209f638(u8 *self, u8 *cmd) {
    u32 a = cmd[3];
    u32 b = cmd[4];
    u8 *p;
    if (a >= 0xc4) a = func_020d0c50(a);
    if (b >= 0xc4) b = func_020d0c50(b);
    p = func_020ba268(a, b);
    if (p != 0) {
        func_02097628(cmd[2], (u8)(func_020b4e18(p, 2) + 0x7f));
    }
    return 0x10;
}
