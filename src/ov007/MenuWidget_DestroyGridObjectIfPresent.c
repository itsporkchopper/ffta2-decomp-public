#include "types.h"

extern void UiObj_Destroy(void *p);

void MenuWidget_DestroyGridObjectIfPresent(void *gridObject)
{
    if (gridObject == 0) return;
    UiObj_Destroy(gridObject);
}
