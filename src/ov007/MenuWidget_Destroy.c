#include "types.h"
extern void UiObj_Destroy(void *object);
void MenuWidget_Destroy(void *widget)
{
    if (widget == 0) return;
    UiObj_Destroy(widget);
}
