#include "types.h"

extern void MI_CpuCopy8(void *dst, void *src, u32 n);

u32 MenuWidget_CopyGridSelectionAndScroll(u8 *s, void *src)
{
    if (s == 0 || src == 0) return 0;
    if (s[0x7c] != 10) return 0;
    MI_CpuCopy8(s + 0x704, src, 6);
    return 1;
}
