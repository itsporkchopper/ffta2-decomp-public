#include "types.h"
typedef struct { u16 id; u16 p; u32 sz; void *buf; } E12;
extern E12 data_021301fc[];
extern void *func_021143f0(u32 a, u32 b);
extern void func_02009650(void *s, void *d, u32 n);
#pragma opt_strength_reduction off
s32 func_020a6f00(u16 id, u32 sz, void *src)
{
    s32 i = 0;
    goto cond;
body:
    {
        E12 *e = &data_021301fc[i];
        if (e->id == 0) {
            e->id = id;
            e->sz = sz;
            e->buf = func_021143f0(4, sz);
            func_02009650(src, e->buf, sz);
            return 1;
        }
    }
    i++;
cond:
    if (i < 12) goto body;
    return 0;
}
