#include "types.h"
typedef struct { u8 pad[0x14]; u16 uploadMark; u16 bufferHeapSelector; s32 bufferAddress; u32 f1c; u32 text; u8 pad2[3]; u8 f27; } UiTextReleaseAccess;
extern void Heap_FreeById(u32, s32 *);
void UiText_ReleaseElementData(UiTextReleaseAccess *textElement)
{
    if (textElement->bufferAddress != -1) {
        if (!(textElement->f27 & 1)) {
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
    textElement->f1c = 0;
}
