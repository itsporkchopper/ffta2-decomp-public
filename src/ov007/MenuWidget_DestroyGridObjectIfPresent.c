#include "types.h"

extern void UiObj_Destroy(void *p);

void MenuWidget_DestroyGridObjectIfPresent(void *p)
{
    if (p == 0) return;
    UiObj_Destroy(p);
}
