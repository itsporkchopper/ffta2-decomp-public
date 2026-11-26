#include "types.h"

extern void UiObj_Destroy(void *a);

void MenuWidget_DestroyObjectIfPresent(void *a)
{
    if (a == 0) {
        return;
    }
    UiObj_Destroy(a);
}
