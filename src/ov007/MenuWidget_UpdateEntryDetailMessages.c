#include "menu_widget_kinds.h"
#include "entry_data.h"
#pragma opt_lifetimes off
extern void *UiElement_FindById(void *elementTable, u32 elementId);
extern void UiText_SetMessage(void *textElement, u32 messageId, u32 c);
extern void UiText_Clear(void *textElement);
extern u32 MenuWidget_IsEntryDispatchAllowed(u32 entryId);
extern u32 MenuWidget_IsEntryCancellationAllowed(u32 entryId, u32 checkGlobalGate);

void MenuWidget_UpdateEntryDetailMessages(MenuWidgetContentLists *contentWindow, u32 populateMessages) {
    MenuEntryDefinition *entryDefinition;
    void *textElement;
    u16 messageId;
    u32 i;
    entryDefinition = SystemData_GetMenuEntryDefinition(contentWindow->contentId);
    if (entryDefinition == 0) {
        return;
    }
    textElement = UiElement_FindById(&contentWindow->widget.object.elementStorage, 0x43);
    if (populateMessages) {
        UiText_SetMessage(textElement, 0x4282, 0);
    } else {
        UiText_Clear(textElement);
    }
    messageId = entryDefinition->detailMessageOffset + 0x428b;
    textElement = UiElement_FindById(&contentWindow->widget.object.elementStorage, 0x44);
    if (populateMessages) {
        UiText_SetMessage(textElement, messageId, 0);
    } else {
        UiText_Clear(textElement);
    }
    textElement = UiElement_FindById(&contentWindow->widget.object.elementStorage, 0x46);
    if (populateMessages) {
        UiText_SetMessage(textElement, 0x4283, 0);
    } else {
        UiText_Clear(textElement);
    }
    messageId = MenuWidget_IsEntryDispatchAllowed(contentWindow->contentId) ? 0x4284 : 0x4285;
    textElement = UiElement_FindById(&contentWindow->widget.object.elementStorage, 0x67);
    if (populateMessages) {
        UiText_SetMessage(textElement, messageId, 0);
    } else {
        UiText_Clear(textElement);
    }
    messageId = MenuWidget_IsEntryCancellationAllowed(contentWindow->contentId, 0) ? 0x4289 : 0x428a;
    textElement = UiElement_FindById(&contentWindow->widget.object.elementStorage, 0x6c);
    if (populateMessages) {
        UiText_SetMessage(textElement, messageId, 0);
    } else {
        UiText_Clear(textElement);
    }
}
