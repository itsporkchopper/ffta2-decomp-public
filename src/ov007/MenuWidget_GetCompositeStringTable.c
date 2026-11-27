#include "types.h"
extern u32 ResourceLoad_GetStringTable(u32 a, u32 b);
void MenuWidget_GetCompositeStringTable(u8 *a, u32 *p, u32 *q)
{
    u32 r = ResourceLoad_GetStringTable(*(u32 *)(a + 0x100), *(u32 *)(a + 0x8c)) + 2;
    if (p != 0) *p = r;
    if (q != 0) *q = 0;
}
