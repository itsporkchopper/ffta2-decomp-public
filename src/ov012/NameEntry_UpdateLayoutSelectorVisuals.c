#include "name_entry_input_presets.h"

typedef struct { u16 elementIds[8]; } NameEntryLayoutElementIdRow;
extern NameEntryLayoutElementIdRow gNameEntryFirstLayoutSelectorHiddenElementId[];

extern UiElement *UiElement_FindById(void *, u32);
extern void UiElement_SetVisibleWithChildren(UiElement *, u32);

#pragma opt_strength_reduction off
void NameEntry_UpdateLayoutSelectorVisuals(NameEntryLayoutSelectorWindow *layoutSelectorWindow)
{
    s32 layoutIndex = 0;
    goto cond;
body:
    {
        UiElement *visualElement;
        const u16 *visualElementIdPair;
        UiElement_SetVisibleWithChildren(UiElement_FindById(&layoutSelectorWindow->header.object.elementStorage, gNameEntryFirstLayoutSelectorHiddenElementId[layoutIndex].elementIds[0]), 0);
        if (layoutIndex == layoutSelectorWindow->selectedLayoutIndex) {
            visualElementIdPair = gNameEntryFirstKeyboardLayoutVariantLimit[layoutIndex].selectedElementIds;
        } else {
            visualElementIdPair = gNameEntryFirstKeyboardLayoutVariantLimit[layoutIndex].unselectedElementIds;
        }
        visualElement = UiElement_FindById(&layoutSelectorWindow->header.object.elementStorage, (layoutIndex == layoutSelectorWindow->focusedLayoutIndex) ? visualElementIdPair[1] : visualElementIdPair[0]);
        visualElement->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
        layoutIndex++;
    }
cond:
    if (layoutIndex < NAME_ENTRY_LAYOUT_COUNT) goto body;
}
#pragma opt_strength_reduction reset
