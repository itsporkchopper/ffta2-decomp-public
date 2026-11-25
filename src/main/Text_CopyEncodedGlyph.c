#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_propagation off
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
void Text_CopyEncodedGlyph(u32 idx, u8 *dst, u32 zeroFillSize, u8 *tab)
{
    u32 recordSizeByte;
    s32 recordOffset;
    u32 off;
    u32 post;
    u32 pre;
    u32 len;
    u32 lo;
    u32 hi;
    s32 paddingByte;
    if (idx == 0) {
        MI_CpuFill8(dst, 0, zeroFillSize);
        return;
    }
    MI_CpuCopy8(&tab[(u16)((u8)idx - 1) * 4 + 2], &recordOffset, 4);
    recordSizeByte = tab[recordOffset];
    paddingByte = (tab + recordOffset)[1];
    hi = (paddingByte >> 4) & 0xf;
    lo = paddingByte & 0xf;
    len = (u8)(recordSizeByte - 4);
    if (hi == 0xf && lo == 0xf) {
        MI_CpuFill8(dst, 0, zeroFillSize);
        return;
    }
    off = recordOffset + 4;
    pre = hi << 2;
    post = lo << 2;
    if (pre != 0) {
        MI_CpuFill8(dst, 0, pre);
        dst += pre;
    }
    MI_CpuCopy8(tab + off, dst, len);
    if (post != 0) {
        MI_CpuFill8(dst + len, 0, post);
    }
}
