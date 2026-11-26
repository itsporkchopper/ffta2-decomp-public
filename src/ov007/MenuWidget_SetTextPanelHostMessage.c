#include "types.h"

extern void func_020e0d24(u32 a);

void MenuWidget_SetTextPanelHostMessage(u8 *p, s16 v)
{
    *(s16 *)(p + 0x84) = v;
    func_020e0d24(0x70);
}
