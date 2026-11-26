#include "types.h"

typedef struct {
    u32 f0, f4;
    u32 pad : 22;
    u32 visible : 1;
    u32 pad2 : 9;
} MenuWidgetElementVisibilityAccess;
extern MenuWidgetElementVisibilityAccess *UiElement_FindById(u8 *a, u32 id);

void MenuWidget_SetElementListVisibility(u8 *window, u16 *elementIds, s32 elementCount, u32 visibilityBit)
{
    s32 elementIndex = 0;
    goto cond;
body:
    {
        MenuWidgetElementVisibilityAccess *element = UiElement_FindById(window + 0x24, elementIds[elementIndex]);
        if (elementIds[elementIndex] == 0x3c) {
            element->visible = 0;
        } else {
            element->visible = visibilityBit;
        }
        elementIndex++;
    }
cond:
    if (elementIndex < elementCount) goto body;
}
