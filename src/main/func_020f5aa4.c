#include "types.h"
extern u8 *func_020f21b8();
extern s32 func_020f2330();
extern void func_020f3870(u32, u32, s32);
void func_020f5aa4(u32 a)
{
    u8 *p = func_020f21b8();
    if (func_020f2330() != 0) {
        return;
    }
    func_020f3870(a, p[3], 0);
}
