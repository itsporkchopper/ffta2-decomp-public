#include "ui_element.h"

s32 UiText_GetBufferAddress(UiTextElement *textElement)
{
    UiElementStorage *storage = textElement->header.storage;
    if (!storage->perCellTextBuffers) {
        return textElement->bufferAddress;
    }
    return textElement->bufferAddress + storage->textBufferSlotBlockCount * (storage->currentCellIndex << 6);
}
