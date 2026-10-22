#include "types.h"

extern u32 func_ov013_02136980(void);
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern u32 func_ov013_021358a0(void *f, u32 a);
extern void func_ov013_021357ec(void);

u16 func_ov013_02135758(u16 a)
{
    u32 m = func_ov013_02136980();
    if (m == 0x8000) {
        func_ov013_02134a14(3);
        func_ov013_02134a04(9);
        return 3;
    }
    if (m == 0) {
        func_ov013_02134a14(0x16);
        func_ov013_02134a04(9);
        return 0x18;
    }
    goto cond;
body:
    a = a + 1;
    if (a > 0x10) return 0x18;
cond:
    if (!(m & (1 << (a - 1)))) goto body;
    return func_ov013_021358a0(func_ov013_021357ec, a);
}
