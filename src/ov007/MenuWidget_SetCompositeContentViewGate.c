#include "types.h"
extern void MenuWidget_SetContentViewGate(u32 a);
void MenuWidget_SetCompositeContentViewGate(u8 *a)
{
    u32 p;
    if (a == 0 || (p = *(u32 *)(a + 0xec)) == 0) return;
    MenuWidget_SetContentViewGate(p);
}
