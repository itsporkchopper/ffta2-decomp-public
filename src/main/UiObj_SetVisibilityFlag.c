#include "ui_object.h"



void UiObj_SetVisibilityFlag(UiObj *object, u8 visibilityValue)
{
    if (object == 0) {
        return;
    }
    object->visible = visibilityValue;
}
