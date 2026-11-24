#include "types.h"

extern void UiObj_Destroy(void *p);

void func_0210cd2c(void *p)
{
    if (p == 0) return;
    UiObj_Destroy(p);
}
