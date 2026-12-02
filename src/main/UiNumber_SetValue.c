#include "ui_element.h"

extern void UiNumber_UpdateDigitImages(UiElement *, s32, u32, u32, u32);

void UiNumber_SetValue(UiCallbackElement *element, u32 flags, u32 value)
{
    UiCallbackElementDescriptor *descriptor = (UiCallbackElementDescriptor *)element->header.descriptor;
    u32 firstDigitIndex;
    UiElementStorage *storage;
    if (descriptor->numberMode != 1) {
        return;
    }
    firstDigitIndex = descriptor->header.elementIndex + 1;
    storage = element->header.storage;
    if (flags == 0) {
        if (element->header.zeroPadDigits) {
            flags |= 1;
        }
    }
    UiNumber_UpdateDigitImages(storage->elements[firstDigitIndex], descriptor->digitRectBase, element->associatedMatchCount, flags, value);
}
