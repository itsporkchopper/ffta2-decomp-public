#include "types.h"
void UiElement_SetDrawCallback(u8 *element, u32 drawCallback, u32 callbackData, u8 callbackFlags)
{
    *(u32 *)(element + 0x14) = callbackData;
    *(u32 *)(element + 0x18) = drawCallback;
    element[0x1c] = callbackFlags;
}
