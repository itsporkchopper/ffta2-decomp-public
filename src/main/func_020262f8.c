#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off

typedef struct {
    u32 w0;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
} E;

extern E data_02128030[4];
extern s32 func_02025b48(u32, u32, u32);
extern u32 func_02027b10(u32, u32);

u32 func_020262f8(u32 a, u32 b)
{
    s32 i;
    E *e;
    u32 t;

    i = 0;
    goto cond;
body:
    e = &data_02128030[i];
    if (e->b6 == a) {
        e->b7 = b;
        t = (u8)b;
        if (func_02025b48(0, e->w0, t) == 0) {
            return 0;
        }
        return func_02027b10(e->w0, e->b7);
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
