#include "types.h"

extern u32 data_027e1368;
extern u8 *EfxSequenceResource_GetOrCreateCommand(s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void func_020387f0(void *, void *);

u8 *EfxSequenceResource_BindCommandEntry(u8 *p, s32 n)
{
    s32 a = p[2];
    u8 *q;
    u8 *r = EfxSequenceResource_GetOrCreateCommand(p[0], p[1]);
    if (r == 0) return 0;
    q = p + 4;
    MI_CpuCopy8(p + 0x10, q, n - 0xc);
    *(u8 **)(r + a * 4 + 0x14) = q;
    func_020387f0(q, q + data_027e1368 + 0xc);
    return p + n;
}
