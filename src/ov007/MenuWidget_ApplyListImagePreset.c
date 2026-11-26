#pragma opt_strength_reduction off
#include "types.h"

typedef struct { u32 pad[2]; u32 pad2 : 22; u32 visible : 1; } MenuWidgetVisibilityElementAccess;

extern MenuWidgetVisibilityElementAccess *UiElement_FindById(void *p, u32 i);
extern void UiImage_SetTextureRectIndex(MenuWidgetVisibilityElementAccess *b);
extern u8 gMenuWidgetListImagePresets[][4];
extern u8 gMenuWidgetListImageElementIds[];

void MenuWidget_ApplyListImagePreset(u8 *window, u32 presetIndex)
{
    s32 elementIndex;
    elementIndex = 0;
    goto cond;
body: {
        MenuWidgetVisibilityElementAccess *element = UiElement_FindById(window + 0x24, gMenuWidgetListImageElementIds[elementIndex]);
        switch (gMenuWidgetListImagePresets[presetIndex][elementIndex]) {
        case 0xfe:
            element->visible = 1;
            break;
        case 0xff:
            element->visible = 0;
            break;
        default:
            UiImage_SetTextureRectIndex(element);
            break;
        }
        elementIndex++;
    }
cond:
    if (elementIndex < 4) goto body;
}
