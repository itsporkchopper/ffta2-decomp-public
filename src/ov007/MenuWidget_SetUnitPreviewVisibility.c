#include "menu_widget_kinds.h"
extern void Battle_SetSpriteDepthOffset(u32 depthOffset);
extern void UnitActor_SetVisibleByUnit(u32 unit, u32 visible);
#pragma opt_strength_reduction off
void MenuWidget_SetUnitPreviewVisibility(MenuWidgetContentLists *window, s32 visible)
{
    s32 previewIndex;
    u32 maskValue = 0; if (visible) { maskValue = 0xfc0; } Battle_SetSpriteDepthOffset(maskValue);
    previewIndex = 0;
    goto cond;
body:
    {
        u32 unit = window->previewUnits[previewIndex];
        if (unit != 0) {
            UnitActor_SetVisibleByUnit(unit, visible != 0 ? 1 : 0);
        }
    }
    previewIndex++;
cond:
    if (previewIndex < window->previewCount) goto body;
}
