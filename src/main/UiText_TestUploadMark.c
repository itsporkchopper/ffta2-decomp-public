#include "types.h"
typedef struct { u8 pad[0x10]; u8 f10; u8 f11; u8 f12; s8 f13; u8 pad2[8]; u32 f1c_0 : 1; u32 f1c_1 : 1; } UiTextBufferOwnerAccess;
typedef struct { u32 pad0; UiTextBufferOwnerAccess *owner; u8 pad[0xc]; u16 uploadMark; } UiTextBufferAccess;
s32 UiText_TestUploadMark(UiTextBufferAccess *textElement)
{
    UiTextBufferOwnerAccess *owner = textElement->owner;
    if (!owner->f1c_1) {
        return textElement->uploadMark;
    }
    return (textElement->uploadMark >> owner->f12) & 1;
}
