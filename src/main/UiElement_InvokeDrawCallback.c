#include "types.h"
typedef struct UiCallbackElementAccess {
    u8 pad[0xc];
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    u32 callbackData;
    void (*drawCallback)(u32, s32, s32, u32, struct UiCallbackElementAccess *, u32);
    u8 callbackFlags;
} UiCallbackElementAccess;
void UiElement_InvokeDrawCallback(UiCallbackElementAccess *element, u32 renderContext)
{
    s32 x = element->x;
    s32 y = element->y;
    if (element->callbackFlags & 1) {
        x = (s16)(x + element->width);
    }
    if (element->callbackFlags & 2) {
        y = (s16)(y + element->height);
    }
    element->drawCallback(element->callbackData, x, y, 0, element, renderContext);
}
