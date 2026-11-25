#include "types.h"

extern void func_ov012_02134f34(u8 *);

void NameEntry_SetLayoutSelectorFocus(u8 *o, s32 i)
{
    if (i >= 3) return;
    *(s32 *)(o + 0x88) = i;
    func_ov012_02134f34(o);
}
