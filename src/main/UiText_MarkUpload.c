#include "types.h"

typedef struct {
    u8 pad0[0x10];
    u8 b10;
    u8 b11;
    u8 b12;
    u8 b13;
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
    u16 uploadMark;
} UiTextBufferAccess;

void UiText_MarkUpload(UiTextBufferAccess *textElement)
{
    UiTextBufferOwnerAccess *owner = textElement->owner;
    if (owner->f1c_1 == 0) {
        textElement->uploadMark = 1;
    }
    textElement->uploadMark = textElement->uploadMark | (1 << owner->b12);
}
