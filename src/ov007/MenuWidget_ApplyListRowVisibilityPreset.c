#pragma opt_strength_reduction off
#include "types.h"
typedef struct { u32 pad[2]; u32 pad2 : 22; u32 visible : 1; } MenuWidgetVisibilityElementView;
typedef struct { u8 elementCount; u8 pad; u16 ids[1]; } MenuWidgetElementIdListView;
typedef struct { u32 visibilityValue; MenuWidgetElementIdListView *elementList; } MenuWidgetVisibilityGroup;
typedef struct { MenuWidgetVisibilityGroup groups[3]; } MenuWidgetVisibilityPreset;
extern MenuWidgetVisibilityElementView *UiElement_FindById(void *p, u32 i);
extern MenuWidgetVisibilityPreset gMenuWidgetListRowVisibilityPresets[];
void MenuWidget_ApplyListRowVisibilityPreset(void *elements, u32 presetIndex)
{
    s32 groupIndex;
    s32 elementIndex;
    MenuWidgetVisibilityPreset *preset;
    preset = gMenuWidgetListRowVisibilityPresets + presetIndex;
    groupIndex = 0;
    goto c1;
b1:
    elementIndex = 0;
    goto c2;
b2:
    {
        MenuWidgetVisibilityElementView *element = UiElement_FindById(elements, preset->groups[groupIndex].elementList->ids[elementIndex]);
        if (preset->groups[groupIndex].elementList->ids[elementIndex] == 6) {
            element->visible = 0;
        } else {
            element->visible = preset->groups[groupIndex].visibilityValue;
        }
        elementIndex++;
    }
c2:
    if (elementIndex < preset->groups[groupIndex].elementList->elementCount) goto b2;
    groupIndex++;
c1:
    if (groupIndex < 3) goto b1;
}
