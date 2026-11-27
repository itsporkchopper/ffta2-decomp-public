#include "types.h"
typedef struct {
    u8 pad[0x7c];
    u8 *childWindow;
} MenuWidgetListChildView;
typedef struct {
    u8 pad[0x10];
    u16 f10;
    u16 rowStepY;
    MenuWidgetListChildView *listState;
} MenuWidgetPreviewListElementView;
typedef struct {
    u8 pad[8];
    u32 unitResourceKey;
    u8 pad2[0x14];
} MenuWidgetUnitPreviewEntryStorage;
typedef struct {
    u8 pad[0x88];
    u16 f88;
    u8 pad2[0x309 - 0x8a];
    u8 previewCount;
    u8 pad3[0x30c - 0x30a];
    s16 mapViewX;
    s16 mapViewY;
    u16 f310;
    u16 rowStepY;
    MenuWidgetUnitPreviewEntryStorage previewEntries[4];
    u32 runtimeUnits[4];
    u8 pad4[0x3f0 - 0x3a4];
    MenuWidgetListChildView *listState;
    u8 pad5[0x3f7 - 0x3f4];
    u8 cachedVisibleRowCount;
    u8 pad6[0x404 - 0x3f8];
    u32 resourceLoadGroup;
} MenuWidgetUnitPreviewListView;
extern MenuWidgetPreviewListElementView *UiElement_FindById(void *a, u32 b);
extern u32 UiList_GetVisibleRowCount(MenuWidgetListChildView *q);
extern void UiList_SetVisibleRowCount(MenuWidgetListChildView *q);
extern void UiElements_SetTextBufferSlotBlockCount(void *a, u32 b);
extern void UiList_SetItemDrawCallback(MenuWidgetListChildView *q, void *cb);
extern void Map_GetViewPosition(void *a, void *b);
extern u8 MenuWidget_CollectEntryPreviews(u32 a, void *b, u32 c);
extern void MI_CpuFill8(void *a, u32 b, u32 c);
extern u32 ResourceLoad_FindUnitByKey(u32 a, u32 b);
extern u32 UnitActor_GetRenderInstanceByUnit(u32 a);
extern void SpriteInstance_SetDepthScalingEnabled(u32 a, u32 b);
extern u32 MenuWidget_DrawUnitPreviewListRow(void);

#pragma opt_strength_reduction off
void MenuWidget_SetupUnitPreviewList(MenuWidgetUnitPreviewListView *window) {
    u8 *childWindow;
    s32 previewIndex;
    MenuWidgetPreviewListElementView *listElement;
    u32 r;
    u32 unitResourceKey;
    listElement = UiElement_FindById((u8 *)window + 0x24, 0x6e);
    window->listState = listElement->listState;
    window->f310 = listElement->f10;
    window->rowStepY = listElement->rowStepY;
    if (window->cachedVisibleRowCount == 0) {
        window->cachedVisibleRowCount = UiList_GetVisibleRowCount(window->listState);
        *(u16 *)((u8 *)window->listState + 0x98) = 0;
        UiList_SetVisibleRowCount(window->listState);
    }
    childWindow = window->listState ? window->listState->childWindow : 0;
    if (childWindow != 0) {
        UiElements_SetTextBufferSlotBlockCount(childWindow + 0x24, 0x3e);
    }
    UiList_SetItemDrawCallback(window->listState, MenuWidget_DrawUnitPreviewListRow);
    Map_GetViewPosition(&window->mapViewX, &window->mapViewY);
    window->previewCount = MenuWidget_CollectEntryPreviews(window->f88, window->previewEntries, 4);
    MI_CpuFill8(window->runtimeUnits, 0, 0x10);
    previewIndex = 0;
    goto cond;
body:
    if ((unitResourceKey = window->previewEntries[previewIndex].unitResourceKey) != 0) {
        r = ResourceLoad_FindUnitByKey(window->resourceLoadGroup, unitResourceKey);
        window->runtimeUnits[previewIndex] = r;
        if (r != 0) {
            r = UnitActor_GetRenderInstanceByUnit(r);
            if (r != 0) {
                SpriteInstance_SetDepthScalingEnabled(r, 0);
            }
        }
    }
    previewIndex++;
cond:
    if (previewIndex < window->previewCount) goto body;
}
#pragma opt_strength_reduction reset
