#include "types.h"

extern s32 ItemSelect_IsClosed(u32 a);
extern void UiObj_Destroy(u32 a);

u32 func_0210b118(u32 a)
{
    if (a == 0) return 0;
    if (ItemSelect_IsClosed(a) == 0) return a;
    UiObj_Destroy(a);
    return 0;
}
