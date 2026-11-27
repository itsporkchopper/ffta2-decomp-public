#include "types.h"
typedef struct { u8 pad[0x9e]; s16 f9e; s16 fa0; s16 fa2; s16 fa4; s16 fa6; s16 fa8; } W;
typedef struct S { u8 pad[0x84]; u8 refreshRequested : 1; } S;
typedef struct { u8 pad[0x7c]; S *categoryPanel; S *helpPanel; u8 b84; u8 pad85[3]; W *listWidget; } O;
typedef struct {
    u32 f0;
    u32 mode;
    u16 itemStorage[0x500];
    u8 itemCount;
    u8 selectedIndex;
    u8 pada[2];
    u16 *selectedItem;
    s32 categoryIndex;
    u8 savedSelection[8];
    u8 savedScroll[8];
} Q;
extern struct { u32 f0; u32 f4_unused; Q *listState; } gItemMenuControlStateStorage;
extern s32 ItemMenu_BuildItemList(u16 *out, s32 type);
extern void UiList_ConfigureGrid(W *w, s32 a, u32 b, u32 c);
extern u32 UiList_GetVisibleRowCount(W *w);
extern void UiList_SetScrollAndSelection(W *w, s32 a, u32 b, u32 c);
extern void ItemInfo_SetItem(u32 a);

void ItemMenu_SetItemCategory(O *listPanel, s32 categoryIndex, s32 restoreSelection)
{
    u32 itemCount;
    s32 firstVisibleIndex;
    W *listWidget;
    gItemMenuControlStateStorage.listState->categoryIndex = categoryIndex;
    gItemMenuControlStateStorage.listState->itemCount = ItemMenu_BuildItemList(gItemMenuControlStateStorage.listState->itemStorage, categoryIndex);
    UiList_ConfigureGrid(listPanel->listWidget, listPanel->listWidget->f9e, gItemMenuControlStateStorage.listState->itemCount, 0);
    if (restoreSelection != 0) {
        gItemMenuControlStateStorage.listState->selectedIndex = gItemMenuControlStateStorage.listState->savedSelection[categoryIndex];
        firstVisibleIndex = gItemMenuControlStateStorage.listState->savedScroll[categoryIndex];
    } else {
        listWidget = listPanel->listWidget;
        if (listWidget == 0) {
            firstVisibleIndex = 0;
        } else {
            firstVisibleIndex = listWidget->fa8 + listWidget->fa2 + listWidget->f9e * listWidget->fa6;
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
    gItemMenuControlStateStorage.listState->selectedItem = &gItemMenuControlStateStorage.listState->itemStorage[gItemMenuControlStateStorage.listState->selectedIndex];
    if (gItemMenuControlStateStorage.listState->mode != 2) {
        ItemInfo_SetItem(*gItemMenuControlStateStorage.listState->selectedItem);
    }
    ((S *)listPanel)->refreshRequested = 1;
    listPanel->categoryPanel->refreshRequested = 1;
    listPanel->helpPanel->refreshRequested = 1;
}
