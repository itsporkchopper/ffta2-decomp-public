#pragma opt_strength_reduction off
#include "ui_object.h"
#include "menu_widget_display_presets.h"


extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiImage_SetTextureRectIndex(UiElement *imageElement, u8 textureRectIndex);

void MenuWidget_ApplyListImagePreset(u8 *window, u32 presetIndex)
{
    s32 elementIndex;
    elementIndex = 0;
    goto cond;
body: {
        UiElement *element = UiElement_FindById(&((UiObj *)window)->elementStorage, gMenuWidgetListImageElementIds.listImageElementIds[elementIndex]);
        switch (gMenuWidgetListImagePresets[presetIndex].elementActions[elementIndex]) {
        case 0xfe:
            element->visible = 1;
            break;
        case 0xff:
            element->visible = 0;
            break;
        default:
            UiImage_SetTextureRectIndex(element, gMenuWidgetListImagePresets[presetIndex].elementActions[elementIndex]);
            break;
        }
        elementIndex++;
    }
cond:
    if (elementIndex < 4) goto body;
}
