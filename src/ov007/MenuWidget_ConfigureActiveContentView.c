#include "menu_widget_kinds.h"
#include "ui_list.h"
extern u16 gMenuWidgetContentViewElementIds[];
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_SetVisibleWithChildren(void *element, u8 visible);
extern void UiList_SetVisibleRowCount(void *list, u32 rowCount);
extern void UiList_ConfigureGrid(void *list, s32 columnCount, u32 itemCount, u32 skipViewRefresh);
extern void UiList_SetScrollAndSelection(void *listWidget, u32 firstVisibleIndex, u32 selectedIndex, u32 sendSelectionEvent);
extern void MenuWidget_NoopContentViewUpdate(void *a, u32 b);
extern void MenuWidget_UpdateEntryGroupDisplays(void *window, u32 displayFlag);
extern void MenuWidget_UpdateEntryDetailMessages(void *contentWindow, u32 populateMessages);
extern void MenuWidget_HideUnitPreviewsIfDisabled(void *window, u32 enabled);

void MenuWidget_ConfigureActiveContentView(MenuWidgetContentLists *window) {
    u32 viewIndex;
    u8 itemCount = 0;
    UiList *viewList;
    viewIndex = 0;
    goto cond;
body:
    {
        if (!(window->viewFlags.contentViewEnabled && viewIndex == window->viewIndex)) {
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
        UiElement_SetVisibleWithChildren(UiElement_FindById(&window->object.elementStorage, gMenuWidgetContentViewElementIds[viewIndex]), 0);
        if (window->viewLists[viewIndex] != 0) {
            window->viewLists[viewIndex]->minimumRowCount = 0;
            UiList_SetVisibleRowCount(window->viewLists[viewIndex], 0);
        }
        }
    }
    viewIndex++;
cond:
    if (viewIndex < MENU_WIDGET_CONTENT_VIEW_COUNT) goto body;
    if (window->viewFlags.contentViewEnabled) {
        {
            void *viewElement = UiElement_FindById(&window->object.elementStorage, gMenuWidgetContentViewElementIds[window->viewIndex]);
            u8 visible = window->viewFlags.contentViewEnabled ? 1 : 0;
            UiElement_SetVisibleWithChildren(viewElement, visible);
        }
        viewList = window->viewLists[window->viewIndex];
        if (viewList != 0) {
            u32 visibleRowCount = window->viewFlags.contentViewEnabled ? window->viewVisibleRowCounts[window->viewIndex] : 0;
            viewList->minimumRowCount = visibleRowCount;
            UiList_SetVisibleRowCount(viewList, visibleRowCount);
            switch (window->viewIndex) {
            case 0:
                itemCount = window->stringSegmentCount;
                break;
            case 1:
                break;
            case 2:
                itemCount = window->iconTextRowCount;
                break;
            case 3:
                itemCount = window->previewCount;
                break;
            }
            UiList_ConfigureGrid(viewList, viewList->columnCount, itemCount, 0);
            UiList_SetScrollAndSelection(viewList, 0, 0, 0);
        }
    }
    UiElement_SetVisibleWithChildren(UiElement_FindById(&window->object.elementStorage, 0x36), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&window->object.elementStorage, 0x3c), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&window->object.elementStorage, 0x47), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&window->object.elementStorage, 0x4d), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&window->object.elementStorage, 0x53), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&window->object.elementStorage, 0x59), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&window->object.elementStorage, 0x5f), 0);
}
