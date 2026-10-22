#include "types.h"

extern void *func_0202ba84(void *p, s32 a);
extern void func_ov000_01fff9fc(void *p, s32 a);
extern void func_ov000_01fff638(void *p, s32 a);
extern void func_ov000_01fff110(void *p, s32 a);
extern void func_ov000_01fffa38(void *p, s32 a);

#pragma opt_strength_reduction off
void *func_0202b9e4(u8 *p, s32 a)
{
    s32 i;
    func_0202ba84(p, a);
    func_ov000_01fff9fc(p + 0x50, a);
    i = 0;
    goto cond;
body:
    {
        s32 k = i * 0x34;
        func_ov000_01fff638(p + 0x94 + k, a);
        func_ov000_01fff110(p + 0xfc + i * 0x10, a);
        func_ov000_01fff638(p + 0x11c + k, a);
        func_ov000_01fff638(p + 0x184 + k, a);
        func_ov000_01fffa38(p + 0x1ec + i * 0xd8, a);
    }
    i++;
cond:
    if (i < 2) goto body;
    return p + 0x3b0;
}
#pragma opt_strength_reduction reset
