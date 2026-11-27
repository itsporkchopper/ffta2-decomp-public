#include "types.h"

typedef struct { u16 h[8]; } E;
extern E gNameEntryFirstLayoutSelectorHiddenElementId[];
extern E gNameEntryFirstKeyboardLayoutVariantLimit[];

extern u8 *UiElement_FindById(void *, u32);
extern void UiElement_SetVisibleWithChildren(u8 *, u32);

#pragma opt_strength_reduction off
void NameEntry_UpdateLayoutSelectorVisuals(u8 *o)
{
    s32 i = 0;
    goto cond;
body:
    {
        u8 *c;
        u16 *q;
        UiElement_SetVisibleWithChildren(UiElement_FindById(o + 0x24, gNameEntryFirstLayoutSelectorHiddenElementId[i].h[0]), 0);
        if (i == o[0x85]) {
            q = &gNameEntryFirstKeyboardLayoutVariantLimit[i].h[4];
        } else {
            q = &gNameEntryFirstKeyboardLayoutVariantLimit[i].h[6];
        }
        c = UiElement_FindById(o + 0x24, (i == *(s32 *)(o + 0x88)) ? q[1] : q[0]);
        *(u32 *)(c + 8) |= 0x400000;
        i++;
    }
cond:
    if (i < 3) goto body;
}
#pragma opt_strength_reduction reset
