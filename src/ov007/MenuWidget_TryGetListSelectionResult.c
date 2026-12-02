#include "menu_widget_kinds.h"
extern u16 MenuWidget_GetListPayloadValue(u32 window);
u32 MenuWidget_TryGetListSelectionResult(MenuWidgetListSelectionHost *window, u8 *resultOut)
{
    u8 resultCode = window->resultCode;
    if (resultCode == 0) {
        return 0;
    }
    switch (resultCode) {
    case 0:
        return 0;
    default:
        break;
    }
    if (resultOut != 0) {
        MenuWidgetListSelectionWorkspace *selectionWorkspace;
        resultOut[0] = resultCode;
        selectionWorkspace = window->selectionWorkspace;
        resultOut[1] = selectionWorkspace->records[selectionWorkspace->selectedRecordIndex].contentSelector;
        *(u16 *)(resultOut + 2) = MenuWidget_GetListPayloadValue((u32)window->contentList);
    }
    return 1;
}
