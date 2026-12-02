#include "ui_element.h"

extern void Heap_FreeById(u32, s32 *);

void UiText_ReleaseElementData(UiTextElement *textElement)
{
    if (textElement->bufferAddress != -1) {
        if (!(textElement->textFlags & UI_TEXT_FLAG_BUFFER_NOT_OWNED)) {
            u32 heapId = 1;
            if (textElement->bufferHeapSelector != 0) {
                heapId = 8;
            }
            Heap_FreeById(heapId, &textElement->bufferAddress);
        }
        textElement->bufferAddress = -1;
    }
    textElement->bufferHeapSelector = 0;
    textElement->uploadMark = 0;
    textElement->text = 0;
    textElement->unk_1c = 0;
}
