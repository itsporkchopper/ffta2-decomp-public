#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    u32 w0;
    u8 b4;
    u8 b5;
    u8 pad[2];
} E;

extern E data_02128030[4];

u32 Efx_ReserveTrackedInstanceSlot(u8 v)
{
    s32 i;
    E *e;

    i = 0;
    goto cond;
body:
    e = &data_02128030[i];
    if (e->b4 == 0) {
        e->b4 = 1;
        e->b5 = v;
        return 1;
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
