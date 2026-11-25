#include "types.h"

extern void func_ov012_02134f34(u8 *);
extern void NameEntry_SetLayoutSelectorFocus(u8 *, s32);
extern void UiObj_CallHandler(u32, s32 *);

void func_ov012_02134fd0(u8 *o, u32 i)
{
    s32 m[3];
    if (i >= 3) return;
    if (i == o[0x85]) return;
    o[0x85] = i;
    func_ov012_02134f34(o);
    if (*(s32 *)(o + 0x88) == -1) return;
    NameEntry_SetLayoutSelectorFocus(o, i);
    m[0] = 0x13;
    m[1] = 1;
    m[2] = *(s32 *)(o + 0x88);
    UiObj_CallHandler(*(u32 *)(o + 0x90), m);
}
