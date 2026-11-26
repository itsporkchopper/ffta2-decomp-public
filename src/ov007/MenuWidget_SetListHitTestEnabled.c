#include "types.h"
extern void UiObj_SetHitTestEnabled(u32 a);
void MenuWidget_SetListHitTestEnabled(u8 *a)
{
    if (a == 0) return;
    UiObj_SetHitTestEnabled(*(u32 *)(a + 0x3f0));
}
