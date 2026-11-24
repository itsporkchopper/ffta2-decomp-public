#include "types.h"

typedef struct { u32 f0; u8 *e[128]; } TT;
extern TT *data_02128f34;
extern void EfxSequenceResource_UpdateLastSelector(void *, s32);

u8 *EfxSequenceResource_BindDescriptor(u8 *p)
{
    u32 id = p[1];
    u8 *q = p + 4;
    s32 i = 0;
    q[0] = id;
    goto cond;
body:
    ((u32 *)q)[i + 11] = 0;
    i++;
cond:
    if (i < 0x10) goto body;
    data_02128f34->e[id] = q;
    data_02128f34->f0++;
    EfxSequenceResource_UpdateLastSelector(q, 0);
    return p + 0x70;
}
