#include "types.h"

typedef struct { s32 detailView; s32 nextDetailView; s32 transitionState; s16 scrollPosition; s16 panelY; s16 scrollTarget; s16 scrollStep; } ItemInfoDetailTransitionStateView;
typedef struct { u8 pad[0x14]; s32 f14; u8 pad2[0x10]; s32 f28; u8 pad3[0xc]; s32 f38; } A;
extern s32 gItemInfoState[];
extern s32 gItemInfoRememberedDetailView[];
extern ItemInfoDetailTransitionStateView gItemInfoDetailPanel;
extern void ItemInfo_RebuildDetailContent(s32);

void ItemInfo_RequestDetailView(s32 detailView)
{
    if (gItemInfoState[10] != 0) {
        gItemInfoRememberedDetailView[0] = detailView;
        return;
    }
    if (detailView == 0) {
        if (gItemInfoDetailPanel.transitionState == 0) return;
        gItemInfoDetailPanel.transitionState = 3;
        gItemInfoDetailPanel.scrollTarget = 0x180;
        gItemInfoDetailPanel.scrollStep = 0x20;
        return;
    }
    switch (gItemInfoDetailPanel.transitionState) {
    case 0:
        gItemInfoDetailPanel.detailView = detailView;
        if (detailView == 3) gItemInfoState[5] = 0;
        gItemInfoDetailPanel.nextDetailView = 0;
        gItemInfoDetailPanel.transitionState = 1;
        gItemInfoDetailPanel.scrollPosition = 0x180;
        gItemInfoDetailPanel.panelY = 0x60;
        gItemInfoDetailPanel.scrollTarget = 0x80;
        gItemInfoDetailPanel.scrollStep = 0x80 - 0xa0;
        ItemInfo_RebuildDetailContent(detailView);
        gItemInfoRememberedDetailView[0] = detailView;
        gItemInfoState[14] = 1;
        return;
    case 1: case 2: case 3: case 4:
        gItemInfoDetailPanel.nextDetailView = detailView;
        gItemInfoDetailPanel.transitionState = 4;
        gItemInfoDetailPanel.scrollTarget = 0x180;
        gItemInfoDetailPanel.scrollStep = 0x20;
        return;
    default:
        return;
    }
}
