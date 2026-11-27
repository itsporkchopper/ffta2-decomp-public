#include "types.h"

typedef struct {
    u32 pad[4];
    u16 f10;
    u8 f12;
    u32 f14;
    u32 f18;
    s32 f1c;
    u32 f20;
} S;

extern void Color_ReleaseTransferResourcePayload(S *s);
extern void Color_AllocateAndQueueTransferBuffer(S *s);
extern void MI_CpuCopy8(u8 *src, void *dst, u32 n);
extern u32 Mem_AllocByCategory(u32 n, u32 b);

u8 *Color_ReadTransferResourcePayload(S *s, u8 *p)
{
    Color_ReleaseTransferResourcePayload(s);
    MI_CpuCopy8(p, &s->f10, 2);
    MI_CpuCopy8(p + 2, &s->f12, 1);
    MI_CpuCopy8(p + 3, &s->f14, 4);
    s->f18 = Mem_AllocByCategory(s->f14, 0);
    s->f20 = Mem_AllocByCategory(s->f14, 0);
    MI_CpuCopy8(p + 7, (void *)s->f18, s->f14);
    Color_AllocateAndQueueTransferBuffer(s);
    return p + 7;
}
