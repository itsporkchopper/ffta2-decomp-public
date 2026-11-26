#include "types.h"
extern u8 gMenuWidgetListPresetVisibleRowCountBase[];
#pragma opt_loop_invariants off
u32 MenuWidget_FindListPresetViewIndex(u32 presetIndex, u32 viewId)
{
    u8 *presetRecord;
    u8 viewIndex;
    if (presetIndex >= 6) return 0;
    if (viewId >= 7) return 0;
    presetRecord = gMenuWidgetListPresetVisibleRowCountBase + presetIndex * 10;
    viewIndex = 0;
    goto cond;
body:
    if (viewId == presetRecord[viewIndex + 6]) return viewIndex;
    viewIndex = (u8)(viewIndex + 1);
cond:
    if (viewIndex < presetRecord[5]) goto body;
    return 0;
}
