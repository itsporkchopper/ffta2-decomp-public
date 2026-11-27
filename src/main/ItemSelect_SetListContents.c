#include "types.h"

typedef struct {
    u8 pad[0x1e8];
    u8 *listWidget;
} O;

typedef struct {
    u8 b0;
    u8 selectionOffset;
    u16 itemCount;
    u16 firstVisibleIndex;
    u16 selectedIndex;
} M;

extern void UiList_ConfigureGrid(void *p, s32 a, s32 b, s32 c);
extern s32 UiList_GetVisibleRowCount(void *p);
extern void MI_CpuCopy8(void *a, void *b, s32 n);
extern void UiList_SetScrollAndSelection(void *p, s32 a, s32 b, s32 c);

void ItemSelect_SetListContents(O *listPanel, M *contents)
{
    s32 visibleCount;
    u32 selectedIndex;

    UiList_ConfigureGrid(listPanel->listWidget, *(s16 *)(listPanel->listWidget + 0x9e), (s16)contents->itemCount, 0);
    if (contents->itemCount != 0) {
        visibleCount = UiList_GetVisibleRowCount(listPanel->listWidget);
        if (contents->itemCount <= visibleCount) {
            contents->firstVisibleIndex = 0;
        } else if (contents->itemCount - contents->firstVisibleIndex < visibleCount) {
            contents->firstVisibleIndex = contents->itemCount - visibleCount;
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
