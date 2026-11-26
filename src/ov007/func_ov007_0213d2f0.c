#include "types.h"
extern void MenuWidget_SetContentViewGate(u32 a);
void func_ov007_0213d2f0(u8 *a)
{
    u32 p;
    if (a == 0 || (p = *(u32 *)(a + 0xec)) == 0) return;
    MenuWidget_SetContentViewGate(p);
}
