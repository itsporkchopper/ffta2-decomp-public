#include "types.h"

extern void UiObj_Destroy(void *object);

void ItemSelect_DestroyWindow(void *window)
{
    if (window == 0) return;
    UiObj_Destroy(window);
}
