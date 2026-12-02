#include "types.h"
#include "ui_list.h"


extern void HitRects_SetEnabled(void *hitRects, u32 enabled);

void UiObj_SetHitRectsEnabled(UiList *object, u32 enabled)
{
    if (object == 0 || object->hitRects == 0) {
        return;
    }
    HitRects_SetEnabled(object->hitRects, (u8)enabled);
}
