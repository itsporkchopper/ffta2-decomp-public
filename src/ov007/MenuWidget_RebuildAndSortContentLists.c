#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "menu_widget_kinds.h"

extern u32 MenuWidget_GetHostListView(u32 choiceKey);
extern u32 MenuWidget_GetCompositeListView(u32 listSelector);
extern void MenuWidget_BuildPresetListSelectionRecords(MenuWidgetListSelectionWorkspace *workspace, u32 presetIndex);
extern void MenuWidget_SortHalfwordContentList(MenuWidgetListSelectionRecord *selectionRecord, u32 mode, u32 key);
extern void MenuWidget_SortByteContentList(MenuWidgetListSelectionRecord *selectionRecord, u32 mode, u32 key);
extern u8 gMenuWidgetResourceSource[];

void MenuWidget_RebuildAndSortContentLists(MenuWidgetListSelectionHost *window, u16 *preferredValues)
{
    u32 listView;
    s32 i;
    u32 presetIndex;
    presetIndex = window->presetIndex;
    if (gMenuWidgetResourceSource[0] == 0) {
        listView = MenuWidget_GetHostListView(presetIndex);
    } else {
        listView = MenuWidget_GetCompositeListView(presetIndex);
    }
    MenuWidget_BuildPresetListSelectionRecords(window->selectionWorkspace, window->presetIndex);
    switch (window->presetIndex) {
    case 1:
    case 2:
        i = 0;
        goto c1;
b1:
        MenuWidget_SortHalfwordContentList(&window->selectionWorkspace->records[i], listView, preferredValues ? preferredValues[i] : 0xffff);
        i++;
c1:
        if (i < window->selectionWorkspace->recordCount) goto b1;
        break;
    case 0:
    case 4:
    case 5:
        i = 0;
        goto c2;
b2:
        MenuWidget_SortByteContentList(&window->selectionWorkspace->records[i], listView, preferredValues ? preferredValues[i] : 0xffff);
        i++;
c2:
        if (i < window->selectionWorkspace->recordCount) goto b2;
        break;
    case 3:
        break;
    }
}
