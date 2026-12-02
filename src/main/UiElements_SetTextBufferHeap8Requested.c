#include "ui_element.h"

void UiElements_SetTextBufferHeap8Requested(UiElementStorage *storage, s32 requested)
{
    u32 requestedBit;
    if (requested != 0) {
        requestedBit = 1;
    } else {
        requestedBit = 0;
    }
    storage->textBufferHeap8Requested = requestedBit;
}
