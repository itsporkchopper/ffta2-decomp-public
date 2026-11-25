#include "types.h"

typedef struct {
    u8 pad0[0x10];
    u8 b10;
    u8 b11;
    u8 b12;
    s8 b13;
    u8 pad14[8];
    u32 f1c_0 : 1;
    u32 f1c_1 : 1;
    u32 f1c_2 : 1;
    u32 f1c_3 : 1;
} UiTextBufferOwnerAccess;

typedef struct {
    u32 f0;
    UiTextBufferOwnerAccess *owner;
    u8 pad8[0xc];
    u16 h14;
    u16 bufferHeapSelector;
    s32 bufferAddress;
} UiTextBufferAccess;

extern void Heap_FreeById(s32 a, s32 *b);
extern s32 Heap_AllocById(s32 a, s32 b);

void UiText_RebuildBuffer(UiTextBufferAccess *textElement)
{
    s32 sz = 0;
    s32 heapId = 1;
    UiTextBufferOwnerAccess *owner;

    if (textElement->bufferAddress != -1) {
        if (textElement->bufferHeapSelector != 0) {
            heapId = 8;
        }
        Heap_FreeById(heapId, &textElement->bufferAddress);
        textElement->bufferAddress = -1;
    }
    owner = textElement->owner;
    if (owner != 0) {
        if (owner->f1c_1 != 0) {
            sz = owner->b11 * (owner->b10 * (owner->b13 << 6));
        }
        if (owner->f1c_3 != 0) {
            textElement->bufferHeapSelector = 1;
            heapId = 8;
        }
    }
    if (sz == 0) {
        textElement->bufferAddress = -1;
        return;
    }
    textElement->bufferAddress = Heap_AllocById(heapId, sz);
}
