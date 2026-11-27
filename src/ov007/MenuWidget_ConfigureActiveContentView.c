#include "types.h"
typedef struct {
    u8 pad[0x24];
    u8 f24[0x63];
    u8 viewIndex;
    u8 pad2[0x1d6 - 0x88];
    u8 view0ItemCount;
    u8 pad3[0x2ec - 0x1d7];
    u32 f0 : 1;
    s32 f1 : 1;
    u8 pad4[0x308 - 0x2f0];
    u8 view2ItemCount;
    u8 view3ItemCount;
    u8 pad5[0x3e4 - 0x30a];
    u8 *viewLists[4];
    u8 viewVisibleRowCounts[4];
} MenuWidgetActiveContentViewAccess;
typedef struct {
    u8 pad[0x98];
    u16 f98;
    u8 pad2[0x9e - 0x9a];
    s16 columnCount;
} MenuWidgetContentViewListAccess;
extern u16 gMenuWidgetContentViewElementIds[];
extern void *UiElement_FindById(void *a, u32 b);
extern void UiElement_SetVisibleWithChildren(void *a, u8 b);
extern void UiList_SetVisibleRowCount(void *a, u32 b);
extern void UiList_ConfigureGrid(void *a, s32 b, u32 c, u32 d);
extern void UiList_SetScrollAndSelection(void *a, u32 b, u32 c, u32 d);
extern void MenuWidget_NoopContentViewUpdate(void *a, u32 b);
extern void MenuWidget_UpdateEntryGroupDisplays(void *a, u32 b);
extern void MenuWidget_UpdateEntryDetailMessages(void *a, u32 b);
extern void MenuWidget_HideUnitPreviewsIfDisabled(void *a, u32 b);

void MenuWidget_ConfigureActiveContentView(MenuWidgetActiveContentViewAccess *window) {
    u32 viewIndex;
    u8 itemCount = 0;
    MenuWidgetContentViewListAccess *viewList;
    viewIndex = 0;
    goto cond;
body:
    {
        if (!(window->f1 && viewIndex == window->viewIndex)) {
        switch (viewIndex) {
        case 0:
            MenuWidget_NoopContentViewUpdate(window, 0);
            break;
        case 1:
            MenuWidget_UpdateEntryGroupDisplays(window, 0);
            break;
        case 2:
            MenuWidget_UpdateEntryDetailMessages(window, 0);
            break;
        case 3:
            MenuWidget_HideUnitPreviewsIfDisabled(window, 0);
            break;
        }
        UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)window + 0x24, gMenuWidgetContentViewElementIds[viewIndex]), 0);
        if (window->viewLists[viewIndex] != 0) {
            ((MenuWidgetContentViewListAccess *)window->viewLists[viewIndex])->f98 = 0;
            UiList_SetVisibleRowCount(window->viewLists[viewIndex], 0);
        }
        }
    }
    viewIndex++;
cond:
    if (viewIndex < 4) goto body;
    if (window->f1) {
        {
            void *viewElement = UiElement_FindById((u8 *)window + 0x24, gMenuWidgetContentViewElementIds[window->viewIndex]);
            u8 visible = window->f1 ? 1 : 0;
            UiElement_SetVisibleWithChildren(viewElement, visible);
        }
        viewList = (MenuWidgetContentViewListAccess *)window->viewLists[window->viewIndex];
        if (viewList != 0) {
            u32 visibleRowCount = window->f1 ? window->viewVisibleRowCounts[window->viewIndex] : 0;
            viewList->f98 = visibleRowCount;
            UiList_SetVisibleRowCount(viewList, visibleRowCount);
            switch (window->viewIndex) {
            case 0:
                itemCount = window->view0ItemCount;
                break;
            case 1:
                break;
            case 2:
                itemCount = window->view2ItemCount;
                break;
            case 3:
                itemCount = window->view3ItemCount;
                break;
            }
            UiList_ConfigureGrid(viewList, viewList->columnCount, itemCount, 0);
            UiList_SetScrollAndSelection(viewList, 0, 0, 0);
        }
    }
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)window + 0x24, 0x36), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)window + 0x24, 0x3c), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)window + 0x24, 0x47), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)window + 0x24, 0x4d), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)window + 0x24, 0x53), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)window + 0x24, 0x59), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)window + 0x24, 0x5f), 0);
}
