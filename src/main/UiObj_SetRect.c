#include "types.h"

typedef struct {
    u8 pad[0x1c];
    u16 xPosition;
    u16 yPosition;
    u16 width;
    u16 height;
    u8 pad2[0x6c - 0x24];
    u16 halfWidth;
    u16 halfHeight;
} UiObjectRectangleSetPrefixView;

void UiObj_SetRect(UiObjectRectangleSetPrefixView *object, u16 x, u16 y, s32 width, u16 height)
{
    if (object == 0) {
        return;
    }
    object->xPosition = x;
    object->yPosition = y;
    object->width = width;
    object->height = height;
    if (object == 0) {
        return;
    }
    object->halfWidth = width >> 1;
    object->halfHeight = height >> 1;
}
