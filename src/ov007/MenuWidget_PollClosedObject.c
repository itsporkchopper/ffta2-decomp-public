#include "types.h"

extern s32 MenuWidget_IsClosed(void *widget);
extern void UiObj_Destroy(void *object);

void *MenuWidget_PollClosedObject(void *object)
{
    if (object == 0) {
        return 0;
    }
    if (MenuWidget_IsClosed(object) == 0) {
        return object;
    }
    UiObj_Destroy(object);
    return 0;
}
