#include "types.h"

extern void UiObj_Destroy(void *p);

void func_ov007_02141e48(void *p)
{
    if (p == 0) return;
    UiObj_Destroy(p);
}
