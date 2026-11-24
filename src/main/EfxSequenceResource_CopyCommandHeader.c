#include "types.h"

typedef struct { u8 pad[2]; u8 f2; } Q;
extern Q *EfxSequenceResource_GetOrCreateCommand(s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);

u8 *EfxSequenceResource_CopyCommandHeader(u8 *p, s32 n)
{
    Q *q = EfxSequenceResource_GetOrCreateCommand(p[0], p[1]);
    if (q == 0) return 0;
    MI_CpuCopy8(p + 4, q, 4);
    MI_CpuCopy8(p + 8, (u8 *)q + 4, q->f2);
    return p + n;
}
