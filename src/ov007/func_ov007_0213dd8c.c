#include "types.h"
extern void UiObj_SetHitTestEnabled(u32 a);
void func_ov007_0213dd8c(u8 *a)
{
    if (a == 0) return;
    UiObj_SetHitTestEnabled(*(u32 *)(a + 0x3f0));
}
