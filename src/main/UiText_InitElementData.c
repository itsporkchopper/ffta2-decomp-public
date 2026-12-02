#include "ui_element.h"
extern s32 Heap_AllocById(u32, u32);
void UiText_InitElementData(UiTextElement *textElement)
{
    UiElementStorage *storage = textElement->header.storage;
    u32 bufferSize = 0;
    s32 bufferAddress;
    if (storage->perCellTextBuffers) {
        bufferSize = storage->cellColumnCount * (storage->cellRowCount * (storage->textBufferSlotBlockCount << 6));
    }
    if (bufferSize == 0) {
        bufferAddress = -1;
    } else {
        bufferAddress = Heap_AllocById(1, bufferSize);
    }
    textElement->bufferAddress = bufferAddress;
    textElement->bufferHeapSelector = 0;
    textElement->uploadMark = 0;
    textElement->color = 0x7fff;
    textElement->paletteIndex = 0;
    textElement->unk_1c = 0;
    textElement->text = 0;
}
