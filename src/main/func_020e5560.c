#include "types.h"

extern void UiObj_Destroy(u8 *o);

void func_020e5560(u8 *o)
{
    if (o == 0) return;
    UiObj_Destroy(o);
}
