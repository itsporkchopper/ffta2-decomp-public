#include "types.h"
typedef struct { u16 id; u16 p; u32 sz; void *buf; } E12;
extern E12 data_021301fc[];
#pragma opt_strength_reduction off
E12 *func_020a6ec0(u32 id)
{
    s32 i = 0;
    E12 *e;
    goto cond;
body:
    e = &data_021301fc[i];
    if (id == e->id) return e;
    i++;
cond:
    if (i < 12) goto body;
    return 0;
}
