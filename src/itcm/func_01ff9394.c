#include "types.h"
extern u32 func_020047e8(void);
extern void func_02005820(u32 a, u32 b, u32 c);
extern void func_02008fb4(u32 a, u32 b, u32 c, u32 d);
extern void func_020093b8(u32 a, u32 b, u32 c);
extern s32 data_0211b984;
void func_01ff9394(s32 a, u32 b, u32 c)
{
    if (a == 0) {
        u32 r = func_020047e8();
        if (data_0211b984 != -1 && c > 0x1c) {
            func_02008fb4(data_0211b984, r + b, 0, c);
        } else {
            func_020093b8(0, r + b, c);
        }
    } else {
        func_02005820(a, b, c);
    }
}
