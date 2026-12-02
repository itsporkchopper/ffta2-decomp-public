#include "types.h"
extern s32 JobLabel_GetAtlasIndex(s32 jobLabelId);
extern s32 ItemInfo_GetSharedGraphicsData(void);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
#pragma opt_strength_reduction off
void JobLabel_CopyTexture(s32 destinationTextureAddress, s32 jobLabelId)
{
    u8 *destinationCursor;
    u8 *sourceCursor;
    s32 k;
    s32 j;
    s32 atlasIndex;
    s32 base;
    s32 i;
    atlasIndex = JobLabel_GetAtlasIndex(jobLabelId);
    base = ItemInfo_GetSharedGraphicsData() + ((s32)(((u32)atlasIndex >> 2) << 12) >> 1);
    base += (((atlasIndex % 4) << 9) >> 1);
    i = 0;
    goto ci;
bi:
    j = 0;
    goto cj;
bj:
    destinationCursor = (u8 *)(destinationTextureAddress + ((j << 3) >> 1) + ((i << 9) >> 1));
    sourceCursor = (u8 *)(base + ((j << 6) >> 1) + ((i << 11) >> 1));
    k = 0;
    goto ck;
bk:
    MI_CpuCopy8(sourceCursor, destinationCursor, 4);
    destinationCursor += 0x20;
    sourceCursor += 4;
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
