#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 viewKind; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 taskActive; u32 f24; u32 f28; u32 shutdownRequested; u32 f30; u32 detailRedrawRequested; u32 fullRefreshRequested; u32 f3c; } gItemInfoState;
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } ItemInfoViewTaskYieldContext;
extern void ItemInfo_PrepareView();
extern void ItemInfo_LoadViewGraphics(s32 viewSelector, ItemInfoViewTaskYieldContext *yieldContext);
extern void ItemInfo_UpdateDetailTransition(void);
extern void ItemInfo_UpdateItemName(void);
extern void ItemInfo_DrawItemStats(void);

void ItemInfo_RunItemViewTask(ItemInfoViewTaskYieldContext *task)
{
    gItemInfoState.viewKind = 2;
    ItemInfo_PrepareView();
    gItemInfoState.taskActive = 1;
    ItemInfo_LoadViewGraphics(1, task);
    goto cond;
body:
    ItemInfo_UpdateDetailTransition();
    if (gItemInfoState.fullRefreshRequested != 0) {
        gItemInfoState.fullRefreshRequested = 0;
        ItemInfo_UpdateItemName();
        ItemInfo_DrawItemStats();
    } else if (gItemInfoState.detailRedrawRequested != 0) {
        gItemInfoState.detailRedrawRequested = 0;
        ItemInfo_DrawItemStats();
    }
    task->yieldCallback(1);
cond:
    if (gItemInfoState.shutdownRequested == 0) goto body;
    gItemInfoState.taskActive = 0;
}
