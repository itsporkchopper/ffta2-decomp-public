#include "types.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_propagation off
typedef struct { void *f0; u32 *f4; } GG;
extern GG data_021301f4;
extern u8 data_02130ef4[];
extern s32 func_02020000(void *);
extern void func_02009650(u32, void *, u32);
extern void func_020a9250(void);
s32 func_020a929c(void)
{
    u32 h[4];
    s32 i;
    GG *g = &data_021301f4;
    if (g->f0 == 0 || g->f4 == 0) return 1;
    if (func_02020000(g->f0) != 0) {
        i = 0;
        goto cond;
body:
        h[i] = data_021301f4.f4[i];
        i++;
cond:
        if (i < 4) goto body;
        { u32 t = h[2] + (h[0] + h[1]) + 0x10; func_02009650((u32)data_021301f4.f4 + t, data_02130ef4, h[3]); }
        func_020a9250();
        return 1;
    }
    return 0;
}
