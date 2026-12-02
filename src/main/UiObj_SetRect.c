#include "ui_object.h"



void UiObj_SetRect(UiObj *object, u16 x, u16 y, s32 width, u16 height)
{
    if (object == 0) {
        return;
    }
    object->xBits = x;
    object->yBits = y;
    object->widthBits = width;
    object->heightBits = height;
    if (object == 0) {
        return;
    }
    object->pivotX = width >> 1;
    object->pivotY = height >> 1;
}
