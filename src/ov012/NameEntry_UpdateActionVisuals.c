#include "types.h"

typedef struct { u16 visualElementIds[4]; } NameEntryActionVisualElementIds;
typedef struct {
    u8 visualVariantCount;
    u8 pad[3];
    NameEntryActionVisualElementIds e[2];
    u8 pad2[0x14 - 4 - 16];
} Row;
typedef struct { u16 h[10]; } H;
typedef struct NameEntryActionVisualAccess {
    u8 pad0[0x24];
    u8 sub[0x85 - 0x24];
    u8 visualVariant;
    u8 pad1[2];
    s32 focusedActionIndex;
    u32 alternateVisualMask;
    s32 inputBlocked : 1;
    s32 fpad : 31;
} NameEntryActionVisualAccess;

extern H gNameEntryFirstActionHiddenElementId[];
extern Row gNameEntryFirstActionVisualVariantCount[];
extern u8 *UiElement_FindById(void *, u32);
extern void UiElement_SetVisibleWithChildren(u8 *, u32);

#pragma opt_strength_reduction off
void NameEntry_UpdateActionVisuals(NameEntryActionVisualAccess *actions)
{
    s32 actionIndex;
    UiElement_SetVisibleWithChildren(UiElement_FindById(actions->sub, 0), 0);
    actionIndex = 0;
    goto cond;
body:
    {
        u16 *visualElementIds;
        u8 *visibleElement;
        UiElement_SetVisibleWithChildren(UiElement_FindById(actions->sub, gNameEntryFirstActionHiddenElementId[actionIndex].h[0]), 0);
        if (actions->visualVariant < gNameEntryFirstActionVisualVariantCount[actionIndex].visualVariantCount) {
            visualElementIds = gNameEntryFirstActionVisualVariantCount[actionIndex].e[actions->visualVariant].visualElementIds;
        } else {
            visualElementIds = ((Row *)((u8 *)gNameEntryFirstActionVisualVariantCount + actionIndex * 0x14))->e[gNameEntryFirstActionVisualVariantCount[actionIndex].visualVariantCount - 1].visualElementIds;
        }
        if (actions->alternateVisualMask & (1 << actionIndex)) visualElementIds += 2;
        visibleElement = UiElement_FindById(actions->sub, (!actions->inputBlocked && actionIndex == actions->focusedActionIndex) ? visualElementIds[1] : visualElementIds[0]);
        *(u32 *)(visibleElement + 8) |= 0x400000;
        actionIndex++;
    }
cond:
    if (actionIndex < 2) goto body;
}
#pragma opt_strength_reduction reset
