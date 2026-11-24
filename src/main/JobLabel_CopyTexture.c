#include "types.h"
extern s32 JobLabel_GetAtlasIndex(s32 a);
extern s32 ItemInfo_GetSharedGraphicsData(void);
extern void MI_CpuCopy8(void *dst, void *src, u32 n);
#pragma opt_strength_reduction off
void JobLabel_CopyTexture(s32 dst0, s32 sel)
{
    u8 *p;
    u8 *q;
    s32 k;
    s32 j;
    s32 x;
    s32 base;
    s32 i;
    x = JobLabel_GetAtlasIndex(sel);
    base = ItemInfo_GetSharedGraphicsData() + ((s32)(((u32)x >> 2) << 12) >> 1);
    base += (((x % 4) << 9) >> 1);
    i = 0;
    goto ci;
bi:
    j = 0;
    goto cj;
bj:
    p = (u8 *)(dst0 + ((j << 3) >> 1) + ((i << 9) >> 1));
    q = (u8 *)(base + ((j << 6) >> 1) + ((i << 11) >> 1));
    k = 0;
    goto ck;
bk:
    MI_CpuCopy8(q, p, 4);
    p += 0x20;
    q += 4;
    k++;
ck:
    if (k < 8) goto bk;
    j++;
cj:
    if (j < 8) goto bj;
    i++;
ci:
    if (i < 2) goto bi;
}
