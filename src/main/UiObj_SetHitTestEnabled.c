#include "types.h"
#include "ui_list.h"


extern void UiObj_SetHitRectsEnabled(UiList *object, u8 enabled);

void UiObj_SetHitTestEnabled(UiList *object, u8 enabled)
{
    if (object != 0) {
        object->hitTestEnabled = enabled;
    }
    UiObj_SetHitRectsEnabled(object, enabled);
}
