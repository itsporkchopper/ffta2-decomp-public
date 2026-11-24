#include "types.h"

extern void UiObj_Destroy(void *a);

void func_ov007_02136140(void *a)
{
    if (a == 0) {
        return;
    }
    UiObj_Destroy(a);
}
