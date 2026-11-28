#include "types.h"
#pragma opt_common_subs off
#pragma opt_propagation off

typedef struct { u32 detailView; u32 nextDetailView; u32 transitionState; s16 scrollPosition; s16 panelY; s16 scrollTarget; s16 scrollStep; } ItemInfoDetailTransitionStateView;
typedef struct { u8 pad[0x34]; u32 detailRedrawRequested; } ItemInfoDetailRedrawStatePrefixView;
extern ItemInfoDetailTransitionStateView gItemInfoDetailPanel[];
extern ItemInfoDetailRedrawStatePrefixView gItemInfoState[];
extern u32 gItemInfoStatComparison;

extern void Bg_SetSubScroll(u32 bgIndex, s32 scrollX, u32 scrollY);
extern u32 Pad_GetPressed(void);
extern void ItemInfo_PreviousAbilityPage(void);
extern void ItemInfo_NextAbilityPage(void);
extern void ItemInfo_ClearDetailContent(void);
extern void ItemInfo_InitDetailPanel(void);
extern void ItemInfo_RequestDetailView(u32 detailView);

void ItemInfo_UpdateDetailTransition(void)
{
    s16 scrollTarget;
    u32 detailRedrawRequestValue;
    switch (gItemInfoDetailPanel[0].transitionState) {
    case 0:
        Bg_SetSubScroll(3, 0x7e - gItemInfoDetailPanel[0].scrollPosition, 1);
        return;
    case 1:
        gItemInfoDetailPanel[0].scrollPosition = gItemInfoDetailPanel[0].scrollPosition + gItemInfoDetailPanel[0].scrollStep;
        gItemInfoState[0].detailRedrawRequested = 1;
        scrollTarget = gItemInfoDetailPanel[0].scrollTarget;
        if (gItemInfoDetailPanel[0].scrollPosition <= scrollTarget) {
            gItemInfoDetailPanel[0].scrollPosition = scrollTarget;
            gItemInfoDetailPanel[0].scrollStep = 0;
            gItemInfoDetailPanel[0].transitionState = 2;
        }
        Bg_SetSubScroll(3, 0x7e - gItemInfoDetailPanel[0].scrollPosition, 1);
        return;
    case 2:
        if (gItemInfoDetailPanel[0].detailView != 4) return;
        if (Pad_GetPressed() & 0x20) {
            ItemInfo_PreviousAbilityPage();
            return;
        }
        if ((Pad_GetPressed() & 0x10) == 0) return;
        ItemInfo_NextAbilityPage();
        return;
    case 3:
        gItemInfoDetailPanel[0].scrollPosition = gItemInfoDetailPanel[0].scrollPosition + gItemInfoDetailPanel[0].scrollStep;
        gItemInfoState[0].detailRedrawRequested = 1;
        scrollTarget = gItemInfoDetailPanel[0].scrollTarget;
        if (gItemInfoDetailPanel[0].scrollPosition >= scrollTarget) {
            gItemInfoDetailPanel[0].scrollPosition = scrollTarget;
            ItemInfo_ClearDetailContent();
            ItemInfo_InitDetailPanel();
        } else {
            if (gItemInfoStatComparison == 2) gItemInfoStatComparison = 0;
        }
        Bg_SetSubScroll(3, 0x7e - gItemInfoDetailPanel[0].scrollPosition, 1);
        return;
    case 4:
        detailRedrawRequestValue = 1;
        gItemInfoDetailPanel[0].scrollPosition = gItemInfoDetailPanel[0].scrollPosition + gItemInfoDetailPanel[0].scrollStep;
        gItemInfoState[0].detailRedrawRequested = detailRedrawRequestValue;
        scrollTarget = gItemInfoDetailPanel[0].scrollTarget;
        if (gItemInfoDetailPanel[0].scrollPosition >= scrollTarget + gItemInfoDetailPanel[0].scrollStep) {
            gItemInfoDetailPanel[0].scrollPosition = scrollTarget;
            ItemInfo_ClearDetailContent();
            gItemInfoDetailPanel[0].detailView = 0;
            gItemInfoDetailPanel[0].transitionState = 0;
            ItemInfo_RequestDetailView(gItemInfoDetailPanel[0].nextDetailView);
        } else {
            if (gItemInfoStatComparison == 2 && gItemInfoDetailPanel[0].nextDetailView != 2) gItemInfoStatComparison = 0;
        }
        Bg_SetSubScroll(3, 0x7e - gItemInfoDetailPanel[0].scrollPosition, 1);
        return;
    }
}
