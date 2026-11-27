#include "types.h"
extern u32 func_0209163c(void);
extern s32 func_02091608(void);
extern void MI_CpuFill8(void *d, u32 v, u32 n);
extern u32 func_020916a8(u32 a);
extern u32 Unit_ResolveSelector(u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern void func_02091738(u32 a);
extern void func_02025cbc(void *a);
extern void func_02091624(u32 a);
extern void func_02091658(void);
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
s32 EventScript_OpCreateSelectedEfxInstance(u8 *self, u8 *p) {
    u8 buf[0x12];
    u8 first = 1;
    s32 j;
    u8 i;
    u32 n;
    u32 t;
    n = func_0209163c();
    if (func_02091608() == 0) return 0x10;
    MI_CpuFill8(buf, 0, 0x12);
    t = p[2] & 0xf;
    if (t == 4) {
        first = 0;
        t = 1;
    }
    buf[0] = t;
    buf[2] = (p[2] >> 4) & 1;
    if (buf[0] == 1) {
        i = 0;
        if (first != 0) {
            buf[5] = n - 1;
            buf[1] = Unit_GetProperty(Unit_ResolveSelector(func_020916a8(i)), 2);
            i = (i + 1) & 0xff;
        } else {
            buf[1] = 0xff;
            buf[5] = n;
        }
        j = 0;
        goto cond;
    body:
        (buf + 6)[j] = Unit_GetProperty(Unit_ResolveSelector(func_020916a8(i)), 2);
        i = (i + 1) & 0xff;
        j++;
    cond:
        if (j < ((volatile u8 *)buf)[5]) goto body;
    } else {
        buf[5] = func_020916a8(0);
        buf[6] = func_020916a8(1);
    }
    func_02091738(0);
    func_02025cbc(buf);
    func_02091624(0);
    func_02091658();
    return 0x10;
}
