#include "types.h"
extern u8 gMenuWidgetListPresetVisibleRowCountBase[];
#pragma opt_loop_invariants off
u32 MenuWidget_FindListPresetViewIndex(u32 a, u32 b)
{
    u8 *row;
    u8 i;
    if (a >= 6) return 0;
    if (b >= 7) return 0;
    row = gMenuWidgetListPresetVisibleRowCountBase + a * 10;
    i = 0;
    goto cond;
body:
    if (b == row[i + 6]) return i;
    i = (u8)(i + 1);
cond:
    if (i < row[5]) goto body;
    return 0;
}
