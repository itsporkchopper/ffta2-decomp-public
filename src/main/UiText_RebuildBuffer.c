#include "ui_element.h"

extern void Heap_FreeById(s32 heapIndex, s32 *address);
extern s32 Heap_AllocById(s32 heapIndex, s32 sizeBytes);

void UiText_RebuildBuffer(UiTextElement *textElement)
{
    s32 bufferByteCount = 0;
    s32 heapId = 1;
    UiElementStorage *storage;

    if (textElement->bufferAddress != -1) {
        if (textElement->bufferHeapSelector != 0) {
            heapId = 8;
        }
        Heap_FreeById(heapId, &textElement->bufferAddress);
        textElement->bufferAddress = -1;
    }
    storage = textElement->header.storage;
    if (storage != 0) {
        if (storage->perCellTextBuffers != 0) {
            bufferByteCount = storage->cellColumnCount * (storage->cellRowCount * (storage->textBufferSlotBlockCount << 6));
        }
        if (storage->textBufferHeap8Requested != 0) {
            textElement->bufferHeapSelector = 1;
            heapId = 8;
        }
    }
    if (bufferByteCount == 0) {
        textElement->bufferAddress = -1;
        return;
    }
    textElement->bufferAddress = Heap_AllocById(heapId, bufferByteCount);
}
