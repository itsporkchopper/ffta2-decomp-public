#include "types.h"

extern u32 data_027e1368;
extern u8 *EfxSequenceResource_AllocateCommandEntry(s32, s32, s32, s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void func_020387f0(void *, void *);

u8 *EfxSequenceResource_CopyCommandEntry(s8 *p, s32 n)
{
    u8 *q = EfxSequenceResource_AllocateCommandEntry((u8)p[0], (u8)p[1], (u8)p[2], p[3], n - 0xc);
    if (q == 0) return 0;
    MI_CpuCopy8(p + 0x10, q, n - 0xc);
    func_020387f0(q, q + data_027e1368);
    return (u8 *)p + n;
}
