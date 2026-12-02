#pragma opt_strength_reduction off
#include "menu_widget_visibility_preset.h"
#include "ui_element.h"
typedef struct { u8 elementCount; u8 pad; u16 ids[]; } MenuWidgetElementIdListView;
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
void MenuWidget_ApplyListRowVisibilityPreset(void *elements, u32 presetIndex)
{
    s32 groupIndex;
    s32 elementIndex;
    const MenuWidgetVisibilityPreset *preset;
    preset = gMenuWidgetListRowVisibilityPresets + presetIndex;
    groupIndex = 0;
    goto c1;
b1:
    elementIndex = 0;
    goto c2;
b2:
    {
        UiElement *element = UiElement_FindById(elements, ((const MenuWidgetElementIdListView *)preset->groups[groupIndex].elementListDescriptor)->ids[elementIndex]);
        if (((const MenuWidgetElementIdListView *)preset->groups[groupIndex].elementListDescriptor)->ids[elementIndex] == 6) {
            element->visible = 0;
        } else {
            element->visible = preset->groups[groupIndex].visibilityBit;
        }
        elementIndex++;
    }
c2:
    if (elementIndex < preset->groups[groupIndex].elementListDescriptor[0]) goto b2;
    groupIndex++;
c1:
    if (groupIndex < 3) goto b1;
}
