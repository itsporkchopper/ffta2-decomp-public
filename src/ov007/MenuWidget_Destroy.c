#include "types.h"
extern void UiObj_Destroy(void *o);
void MenuWidget_Destroy(void *o)
{
    if (o == 0) return;
    UiObj_Destroy(o);
}
