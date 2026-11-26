#include "types.h"

extern void MI_CpuCopy8(void *dst, void *src, u32 n);

u32 MenuWidget_CopyGridSelectionAndScroll(u8 *grid, void *selectionAndScrollOut)
{
    if (grid == 0 || selectionAndScrollOut == 0) return 0;
    if (grid[0x7c] != 10) return 0;
    MI_CpuCopy8(grid + 0x704, selectionAndScrollOut, 6);
    return 1;
}
