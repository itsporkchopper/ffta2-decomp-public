#include "menu_widget_kinds.h"
#pragma opt_lifetimes off
extern u32 gTextEntryDetailSubstitutionValue;
extern UiChildListElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern u32 UiList_GetVisibleRowCount(UiList *list);
extern void UiList_SetVisibleRowCount(UiList *list, s32 rowCount);
extern void UiElements_SetTextBufferSlotBlockCount(void *elementStorage, u32 textBufferSlotBlockCount);
extern void UiList_SetItemDrawCallback(UiList *list, void *drawCallback);
extern u32 ResourceLoad_GetItemIconTexture(u32 group);
extern void UiImage_SetTexture(void *imageElement, u32 texture);
extern u32 MenuWidget_DrawIconTextListItem(void);

void MenuWidget_SetupIconTextList(MenuWidgetContentLists *window) {
    MenuWidgetContentIconTextRow *row;
    u8 *childWindow;
    s32 sourceIndex;
    MenuWidgetEntryResultValues *menuWidgetIconTextSource;
    window->iconTextList = UiElement_FindById(&window->widget.object.elementStorage, 0x65)->childList;
    if (window->iconTextListVisibleRowCount == 0) {
        window->iconTextListVisibleRowCount = UiList_GetVisibleRowCount(window->iconTextList);
        window->iconTextList->minimumRowCount = 0;
        UiList_SetVisibleRowCount(window->iconTextList, 0);
    }
    childWindow = window->iconTextList ? (u8 *)window->iconTextList->renderObject : 0;
    if (childWindow != 0) {
        UiElements_SetTextBufferSlotBlockCount(&((UiObj *)childWindow)->elementStorage, 0x3e);
    }
    UiList_SetItemDrawCallback(window->iconTextList, MenuWidget_DrawIconTextListItem);
    if (window->contentMode != 0) {
        return;
    }
    menuWidgetIconTextSource = (MenuWidgetEntryResultValues *)ResourceLoad_GetItemIconTexture((u32)window->resourceLoadGroup);
    childWindow = window->iconTextList ? (u8 *)window->iconTextList->renderObject : 0;
    UiImage_SetTexture(UiElement_FindById(&((UiObj *)childWindow)->elementStorage, 3), (u32)menuWidgetIconTextSource);
    window->iconTextRowCount = 0;
    window->viewFlags.hasLeadingTextRow = 0;
    if (window->iconTextSource->unk_00 != 0) {
        gTextEntryDetailSubstitutionValue = window->iconTextSource->unk_00;
        row = &window->iconTextRows[window->iconTextRowCount];
        row->messageId = 0xaffa;
        row->rowKind = 0;
        row->displayedValue = 0xff;
        window->iconTextRowCount++;
        window->viewFlags.hasLeadingTextRow = 1;
    }
    sourceIndex = 0;
    goto cond;
body:
    row = &window->iconTextRows[window->iconTextRowCount];
    row->messageId = menuWidgetIconTextSource->entries[sourceIndex].value + 0x2af8;
    row->rowKind = 1;
    row->displayedValue = window->iconTextSource->entries[sourceIndex].code;
    sourceIndex++;
    window->iconTextRowCount++;
cond:
    menuWidgetIconTextSource = window->iconTextSource;
    if (sourceIndex < menuWidgetIconTextSource->entryCount) goto body;
}
