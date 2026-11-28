#include "types.h"

typedef struct { u16 h[8]; } E;
extern E gNameEntryFirstLayoutSelectorHiddenElementId[];
extern E gNameEntryFirstKeyboardLayoutVariantLimit[];

extern u8 *UiElement_FindById(void *, u32);
extern void UiElement_SetVisibleWithChildren(u8 *, u32);

#pragma opt_strength_reduction off
void NameEntry_UpdateLayoutSelectorVisuals(u8 *layoutSelectorWindow)
{
    s32 layoutIndex = 0;
    goto cond;
body:
    {
        u8 *visualElement;
        u16 *visualElementIdPair;
        UiElement_SetVisibleWithChildren(UiElement_FindById(layoutSelectorWindow + 0x24, gNameEntryFirstLayoutSelectorHiddenElementId[layoutIndex].h[0]), 0);
        if (layoutIndex == layoutSelectorWindow[0x85]) {
            visualElementIdPair = &gNameEntryFirstKeyboardLayoutVariantLimit[layoutIndex].h[4];
        } else {
            visualElementIdPair = &gNameEntryFirstKeyboardLayoutVariantLimit[layoutIndex].h[6];
        }
        visualElement = UiElement_FindById(layoutSelectorWindow + 0x24, (layoutIndex == *(s32 *)(layoutSelectorWindow + 0x88)) ? visualElementIdPair[1] : visualElementIdPair[0]);
        *(u32 *)(visualElement + 8) |= 0x400000;
        layoutIndex++;
    }
cond:
    if (layoutIndex < 3) goto body;
}
#pragma opt_strength_reduction reset
