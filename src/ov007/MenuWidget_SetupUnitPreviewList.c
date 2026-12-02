#include "menu_widget_kinds.h"
extern UiChildListElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern u32 UiList_GetVisibleRowCount(UiList *listState);
extern void UiList_SetVisibleRowCount(UiList *listState, s32 rowCount);
extern void UiElements_SetTextBufferSlotBlockCount(void *elementStorage, u32 textBufferSlotBlockCount);
extern void UiList_SetItemDrawCallback(UiList *listState, void *drawCallback);
extern void Map_GetViewPosition(void *viewXOut, void *viewYOut);
extern u8 MenuWidget_CollectEntryPreviews(u32 entrySourceKey, MenuWidgetContentPreviewEntry *previewsOut, u32 c);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 ResourceLoad_FindUnitByKey(u32 group, u32 key);
extern u32 UnitActor_GetRenderInstanceByUnit(u32 unit);
extern void SpriteInstance_SetDepthScalingEnabled(u32 spriteInstance, u32 enabled);
extern u32 MenuWidget_DrawUnitPreviewListRow(void);

#pragma opt_strength_reduction off
void MenuWidget_SetupUnitPreviewList(MenuWidgetContentLists *window) {
    u8 *childWindow;
    s32 previewIndex;
    UiChildListElement *listElement;
    u32 r;
    u32 unitResourceKey;
    listElement = UiElement_FindById(&window->widget.object.elementStorage, 0x6e);
    window->previewList = listElement->childList;
    window->previewListWidth = listElement->header.widthBits;
    window->previewRowStepY = listElement->header.heightBits;
    if (window->previewListVisibleRowCount == 0) {
        window->previewListVisibleRowCount = UiList_GetVisibleRowCount(window->previewList);
        window->previewList->minimumRowCount = 0;
        UiList_SetVisibleRowCount(window->previewList, 0);
    }
    childWindow = window->previewList ? (u8 *)window->previewList->renderObject : 0;
    if (childWindow != 0) {
        UiElements_SetTextBufferSlotBlockCount(&((UiObj *)childWindow)->elementStorage, 0x3e);
    }
    UiList_SetItemDrawCallback(window->previewList, MenuWidget_DrawUnitPreviewListRow);
    Map_GetViewPosition(&window->mapViewX, &window->mapViewY);
    window->previewCount = MenuWidget_CollectEntryPreviews(window->contentId, window->previewEntries, MENU_WIDGET_CONTENT_PREVIEW_COUNT);
    MI_CpuFill8(window->previewUnits, 0, sizeof(window->previewUnits));
    previewIndex = 0;
    goto cond;
body:
    if ((unitResourceKey = window->previewEntries[previewIndex].units[0]) != 0) {
        r = ResourceLoad_FindUnitByKey((u32)window->previewResourceLoadGroup, unitResourceKey);
        window->previewUnits[previewIndex] = r;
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
