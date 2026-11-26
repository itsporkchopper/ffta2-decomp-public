#include "types.h"

extern BOOL func_ov007_02141e2c(u32 a);
extern void UiObj_Destroy(u32 a);

u32 MenuWidget_DestroyGridChildWhenClosed(u32 a)
{
    if (a == 0) {
        return 0;
    }
    if (func_ov007_02141e2c(a) == 0) {
        return a;
    }
    UiObj_Destroy(a);
    return 0;
}
