#include "types.h"

extern struct { u8 pageIndex, pageCount; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 viewKind; u32 padc; u32 f10; u32 selectedUnit; u32 f18; u32 f1c; u32 taskActive; u32 f24; u32 pad28; u32 shutdownRequested; u32 textRedrawRequested; u32 detailRedrawRequested; u32 fullRefreshRequested; } gItemInfoState;
extern struct { u32 detailView; u32 pad; u32 f8; } gItemInfoDetailPanel;
extern u8 gItemInfoStatComparison[];
extern u32 gItemInfoRememberedDetailView;
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } ItemInfoViewTaskYieldContext;

extern void ItemInfo_PrepareView();
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void ItemInfo_LoadViewGraphics(s32 viewSelector, ItemInfoViewTaskYieldContext *yieldContext);
extern void ItemInfo_RequestDetailView(u32 detailView);
extern void ItemInfo_UpdateDetailTransition(void);
extern void ItemInfo_UpdateUnitLabels(void);
extern void ItemInfo_RebuildDetailContent(u32 detailMode);
extern void ItemInfo_DrawUnitStats(void);
extern void ItemInfo_DrawSprites(s32 refreshOamRange);

void ItemInfo_RunUnitViewTask(ItemInfoViewTaskYieldContext *task)
{
    gItemInfoState.viewKind = 1;
    ItemInfo_PrepareView();
    MI_CpuFill8(gItemInfoStatComparison, 0, 0x14);
    gItemInfoState.taskActive = 1;
    ItemInfo_LoadViewGraphics(0, task);
    if (gItemInfoState.selectedUnit != 0) {
        ItemInfo_RequestDetailView(gItemInfoRememberedDetailView);
    }
    goto cond;
body:
    ItemInfo_UpdateDetailTransition();
    if (gItemInfoState.fullRefreshRequested != 0) {
        gItemInfoState.fullRefreshRequested = 0;
        gItemInfoState.pageIndex = 0;
        gItemInfoState.pageCount = 0;
        ItemInfo_UpdateUnitLabels();
        ItemInfo_RebuildDetailContent(gItemInfoDetailPanel.detailView);
        ItemInfo_DrawUnitStats();
    } else if (gItemInfoState.detailRedrawRequested != 0) {
        gItemInfoState.detailRedrawRequested = 0;
        ItemInfo_DrawSprites(1);
    } else if (gItemInfoState.textRedrawRequested != 0) {
        gItemInfoState.textRedrawRequested = 0;
        ItemInfo_RebuildDetailContent(gItemInfoDetailPanel.detailView);
        ItemInfo_DrawSprites(1);
    }
    task->yieldCallback(1);
cond:
    if (gItemInfoState.shutdownRequested == 0) goto body;
    gItemInfoState.taskActive = 0;
}
