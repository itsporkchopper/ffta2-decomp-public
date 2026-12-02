#include "types.h"
#include "ui_list.h"

typedef struct {
    u8 pad[0x1e8];
    UiList *listWidget;
} ItemSelectListContentsPanelAccess;

typedef struct {
    u8 categoryId;
    u8 selectionOffset;
    u16 itemCount;
    u16 firstVisibleIndex;
    u16 selectedIndex;
} ItemSelectListContentsPrefixView;

extern void UiList_ConfigureGrid(void *listWidget, s32 columnCount, s32 itemCount, s32 skipViewRefresh);
extern s32 UiList_GetVisibleRowCount(void *listWidget);
extern void MI_CpuCopy8(void *source, void *destination, s32 byteCount);
extern void UiList_SetScrollAndSelection(void *listWidget, s32 firstVisibleIndex, s32 selectedIndex, s32 sendSelectionEvent);

void ItemSelect_SetListContents(ItemSelectListContentsPanelAccess *listPanel, ItemSelectListContentsPrefixView *contents)
{
    s32 visibleRowCount;
    u32 selectedIndex;

    UiList_ConfigureGrid(listPanel->listWidget, listPanel->listWidget->columnCount, (s16)contents->itemCount, 0);
    if (contents->itemCount != 0) {
        visibleRowCount = UiList_GetVisibleRowCount(listPanel->listWidget);
        if (contents->itemCount <= visibleRowCount) {
            contents->firstVisibleIndex = 0;
        } else if (contents->itemCount - contents->firstVisibleIndex < visibleRowCount) {
            contents->firstVisibleIndex = contents->itemCount - visibleRowCount;
        }
        if (contents->selectionOffset == 0xff) {
            selectedIndex = contents->selectedIndex;
        } else {
            selectedIndex = (u16)(contents->firstVisibleIndex + contents->selectionOffset);
        }
        if (selectedIndex >= contents->itemCount) {
            selectedIndex = (u16)(contents->itemCount - 1);
        }
        contents->selectedIndex = selectedIndex;
    } else {
        contents->firstVisibleIndex = 0;
        contents->selectedIndex = 0;
    }
    MI_CpuCopy8(contents, (u8 *)listPanel + 0x88, 0x10);
    UiList_SetScrollAndSelection(listPanel->listWidget, contents->firstVisibleIndex, contents->selectedIndex, 0);
}
