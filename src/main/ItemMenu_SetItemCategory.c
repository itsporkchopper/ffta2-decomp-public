#include "types.h"
#include "ui_list.h"
typedef struct ItemMenuPanelRefreshView { u8 pad[0x84]; u8 refreshRequested : 1; } ItemMenuPanelRefreshView;
typedef struct { u8 pad[0x7c]; ItemMenuPanelRefreshView *categoryPanel; ItemMenuPanelRefreshView *helpPanel; u8 b84; u8 pad85[3]; UiList *listWidget; } ItemMenuListPanelView;
typedef struct {
    u32 interactionState;
    u32 menuMode;
    u16 itemIds[0x500];
    u8 itemCount;
    u8 selectedIndex;
    u8 pada[2];
    u16 *selectedItem;
    s32 categoryIndex;
    u8 savedSelection[8];
    u8 savedScroll[8];
} ItemMenuListStateAccess;
extern struct { u32 f0; u32 f4_unused; ItemMenuListStateAccess *listState; } gItemMenuControlStateStorage;
extern s32 ItemMenu_BuildItemList(u16 *itemIds, s32 categoryIndex);
extern void UiList_ConfigureGrid(UiList *list, s32 columnCount, u32 itemCount, u32 skipViewRefresh);
extern u32 UiList_GetVisibleRowCount(UiList *listWidget);
extern void UiList_SetScrollAndSelection(UiList *listWidget, s32 firstVisibleIndex, u32 selectedIndex, u32 sendSelectionEvent);
extern void ItemInfo_SetItem(u32 itemId);

void ItemMenu_SetItemCategory(ItemMenuListPanelView *listPanel, s32 categoryIndex, s32 restoreSelection)
{
    u32 itemCount;
    s32 firstVisibleIndex;
    UiList *listWidget;
    gItemMenuControlStateStorage.listState->categoryIndex = categoryIndex;
    gItemMenuControlStateStorage.listState->itemCount = ItemMenu_BuildItemList(gItemMenuControlStateStorage.listState->itemIds, categoryIndex);
    UiList_ConfigureGrid(listPanel->listWidget, listPanel->listWidget->columnCount, gItemMenuControlStateStorage.listState->itemCount, 0);
    if (restoreSelection != 0) {
        gItemMenuControlStateStorage.listState->selectedIndex = gItemMenuControlStateStorage.listState->savedSelection[categoryIndex];
        firstVisibleIndex = gItemMenuControlStateStorage.listState->savedScroll[categoryIndex];
    } else {
        listWidget = listPanel->listWidget;
        if (listWidget == 0) {
            firstVisibleIndex = 0;
        } else {
            firstVisibleIndex = listWidget->scrollColumn + listWidget->cursorColumn + listWidget->columnCount * listWidget->scrollRow;
        }
    }
    itemCount = gItemMenuControlStateStorage.listState->itemCount;
    if (firstVisibleIndex > (s32)(itemCount - UiList_GetVisibleRowCount(listPanel->listWidget))) {
        itemCount = gItemMenuControlStateStorage.listState->itemCount;
        firstVisibleIndex = itemCount - UiList_GetVisibleRowCount(listPanel->listWidget);
    }
    if (gItemMenuControlStateStorage.listState->selectedIndex >= itemCount) {
        gItemMenuControlStateStorage.listState->selectedIndex = itemCount - 1;
        gItemMenuControlStateStorage.listState->savedSelection[categoryIndex] = gItemMenuControlStateStorage.listState->selectedIndex;
    }
    UiList_SetScrollAndSelection(listPanel->listWidget, firstVisibleIndex, gItemMenuControlStateStorage.listState->selectedIndex, 0);
    gItemMenuControlStateStorage.listState->selectedItem = &gItemMenuControlStateStorage.listState->itemIds[gItemMenuControlStateStorage.listState->selectedIndex];
    if (gItemMenuControlStateStorage.listState->menuMode != 2) {
        ItemInfo_SetItem(*gItemMenuControlStateStorage.listState->selectedItem);
    }
    ((ItemMenuPanelRefreshView *)listPanel)->refreshRequested = 1;
    listPanel->categoryPanel->refreshRequested = 1;
    listPanel->helpPanel->refreshRequested = 1;
}
