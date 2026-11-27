#include "types.h"
extern s32 func_0209163c(void);
extern s32 func_02091608(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern s32 func_020916a8(u32 i);
extern s32 Unit_ResolveSelector(u32 a);
extern s32 Unit_GetProperty(s32 o, s32 m);
extern void func_02025cbc(void *p);
extern void func_02091624(u32 a);
extern void func_02091658(void);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 EventScript_OpCreateTrackedEfxInstance(void *s, u8 *a) {
    u8 buf[0x12];
    s32 n = func_0209163c();
    s32 k; u8 i;
    if (func_02091608() == 0) return 0x10;
    MI_CpuFill8(buf, 0, 0x12);
    buf[0] = a[3];
    buf[2] = 1;
    buf[3] = 1;
    buf[4] = a[2];
    if (buf[0] == 1) {
        i = 0;
        buf[5] = n - 1;
        buf[1] = Unit_GetProperty(Unit_ResolveSelector(func_020916a8(i)), 2);
        i++;
        k = 0;
        goto cond;
    body:
        (buf + 6)[k] = Unit_GetProperty(Unit_ResolveSelector(func_020916a8(i)), 2);
        i++;
        k++;
    cond:
        if (k < buf[5]) goto body;
    } else {
        buf[5] = func_020916a8(0);
        buf[6] = func_020916a8(1);
    }
    func_02025cbc(buf);
    func_02091624(0);
    func_02091658();
    return 0x10;
}
