#include "types.h"

extern void UiObj_Destroy(u32);

void func_ov012_02133460(u32 *self) {
    s32 i = 0;
    goto cond;
body:
    if (self[i + 1] != 0) UiObj_Destroy(self[i + 1]);
    i++;
cond:
    if (i < 5) goto body;
}
