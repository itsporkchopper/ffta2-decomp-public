#include "types.h"
typedef struct { u8 pad[0x10]; u8 f10; u8 f11; u8 f12; s8 f13; u8 pad2[8]; u32 f1c; u32 f1c_b : 32; } Dd;
typedef struct { u8 pad[0x10]; u8 f10; u8 f11; u8 f12; s8 f13; u8 pad2[8]; u32 f1c_0 : 1; u32 f1c_1 : 1; } UiTextBufferOwnerAccess;
typedef struct { u32 pad0; UiTextBufferOwnerAccess *owner; u8 pad[0xc]; u16 uploadMark; u16 bufferHeapSelector; s32 bufferAddress; u32 f1c; u32 text; u16 color; u8 paletteIndex; } UiTextBufferAccess;
extern s32 Heap_AllocById(u32, u32);
void UiText_InitElementData(UiTextBufferAccess *textElement)
{
    UiTextBufferOwnerAccess *owner = textElement->owner;
    u32 bufferSize = 0;
    s32 bufferAddress;
    if (owner->f1c_1) {
        bufferSize = owner->f11 * (owner->f10 * (owner->f13 << 6));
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
    textElement->f1c = 0;
    textElement->text = 0;
}
