#include "types.h"

extern void func_ov012_02135420(u8 *);

void NameEntry_SetActionAlternateVisual(u8 *o, u32 i, s32 c)
{
    if (o == 0) return;
    if (c != 0) {
        *(u32 *)(o + 0x8c) |= 1 << i;
    } else {
        *(u32 *)(o + 0x8c) &= ~(1 << i);
    }
    func_ov012_02135420(o);
}
