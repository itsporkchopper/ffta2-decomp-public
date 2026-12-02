#include "menu_widget_list_preset.h"
#include "types.h"
#pragma opt_loop_invariants off
u32 MenuWidget_FindListPresetViewIndex(u32 presetIndex, u32 viewId)
{
    MenuWidgetListPresetRecord *presetRecord;
    u8 viewIndex;
    if (presetIndex >= 6) return 0;
    if (viewId >= 7) return 0;
    presetRecord = &gMenuWidgetListPresetVisibleRowCountBase[presetIndex];
    viewIndex = 0;
    goto cond;
body:
    if (viewId == presetRecord->views[viewIndex]) return viewIndex;
    viewIndex = (u8)(viewIndex + 1);
cond:
    if (viewIndex < presetRecord->viewCount) goto body;
    return 0;
}
