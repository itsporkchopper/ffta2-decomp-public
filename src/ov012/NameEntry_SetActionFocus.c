#include "types.h"

extern void func_ov012_02135420(u8 *);

void NameEntry_SetActionFocus(u8 *o, s32 i)
{
    if (i >= 2) return;
    *(s32 *)(o + 0x88) = i;
    func_ov012_02135420(o);
}
