#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

extern void MI_CpuCopy8(u8 *, u8 *, u32);

void Graphics_ConvertIndexedPixelData(u8 *dst, u8 *src, s32 destinationFormat, s32 sourceFormat, u8 destinationRowBytes, s32 sourceRowBytes, u32 paletteBank)
{
    s32 i;
    s32 cc = sourceRowBytes;
    u32 pp = paletteBank;
    u32 sourceByte;
    u32 pixel0;
    u32 pixel2;
    u32 pixel1;
    u32 pixel3;
    s32 destinationIndex;
    if (destinationFormat + 1 == sourceFormat - 2) {
        MI_CpuCopy8(src, dst, destinationRowBytes);
        return;
    }
    if (destinationFormat != 0 || sourceFormat != 2) {
        return;
    }
    i = 0;
    goto cond;
body:
    sourceByte = src[i];
    pixel0 = sourceByte & 3;
    pixel1 = (sourceByte >> 2) & 3;
    pixel2 = (sourceByte >> 4) & 3;
    pixel3 = (sourceByte >> 6) & 3;
    if (pixel0 != 0) pixel0 += (pp << 2);
    if (pixel1 != 0) pixel1 += (pp << 2);
    if (pixel2 != 0) pixel2 += (pp << 2);
    if (pixel3 != 0) pixel3 += (pp << 2);
    destinationIndex = i << 1;
    dst[destinationIndex] = pixel0 | (pixel1 << 4);
    dst[destinationIndex + 1] = pixel2 | (pixel3 << 4);
    i++;
cond:
    if (i < cc) goto body;
}
