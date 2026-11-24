#include "types.h"
extern void UiObj_Destroy(void *o);
void func_ov007_0213de9c(void *o)
{
    if (o == 0) return;
    UiObj_Destroy(o);
}
