#include "types.h"

extern void UiObj_Destroy(void *object);

void MenuWidget_DestroyObjectIfPresent(void *object)
{
    if (object == 0) {
        return;
    }
    UiObj_Destroy(object);
}
