#include "types.h"

extern void UiObj_Destroy(void *p);

void ItemSelect_DestroyWindow(void *p)
{
    if (p == 0) return;
    UiObj_Destroy(p);
}
