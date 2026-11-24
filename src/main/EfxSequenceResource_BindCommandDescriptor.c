#include "types.h"

typedef struct { u32 f0; u8 *e[128]; } TT;
extern TT *data_02128f34;
extern void MI_CpuFill8(void *, s32, s32);

u8 *EfxSequenceResource_BindCommandDescriptor(u8 *p, s32 n)
{
    u8 *q = p + 4;
    s32 c;
    *(u8 **)(data_02128f34->e[p[0]] + p[1] * 4 + 0x2c) = q;
    c = q[3];
    if (c == 0) c = 0x10;
    MI_CpuFill8(q + 0x14, 0, c * 4);
    return p + n;
}
