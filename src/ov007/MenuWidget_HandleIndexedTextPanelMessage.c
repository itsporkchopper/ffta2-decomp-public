#include "menu_widget_kinds.h"

extern void MenuWidget_UpdateIndexedTextPanel(void *indexedTextPanel, u32 viewId);
extern void UiObj_ShowTree(void *treeCursor);
extern void UiObj_HideTree(void *treeCursor);
extern void UiObj_Destroy(void *object);
extern s32 Stub_ReturnZero(void *object, s32 value);
extern void UiTextPanel_Show(u32 groupSelector, u32 panelId, u32 messageId, u32 verticalSlotIndex);
extern void UiTextPanel_HideById(u32 panelId);

u32 MenuWidget_HandleIndexedTextPanelMessage(MenuWidgetIndexedTextPanel *window, u32 *message)
{
    switch (message[0]) {
    case 1: {
        u8 *initArgs = (u8 *)message[1];
        window->widget.lifecycleWord = 0;
        window->widget.kind = MENU_WIDGET_KIND_INDEXED_TEXT_PANEL;
        window->viewId = initArgs[0];
        UiTextPanel_Show(1, 0x63, 0x4274, 0);
        MenuWidget_UpdateIndexedTextPanel(window, window->viewId);
        UiObj_ShowTree(window);
        break;
    }
    case 5:
        window->widget.lifecycleFlags.ready = 1;
        break;
    case 4:
        UiTextPanel_HideById(0x63);
        break;
    case 8:
        if (window->widget.lifecycleFlags.closeRequested) {
            UiObj_HideTree(window);
            window->widget.lifecycleFlags.closeRequested = 0;
        }
        break;
    case 6:
        window->widget.lifecycleFlags.closed = 1;
        if (window->widget.lifecycleFlags.destroyWhenClosed) {
            UiObj_Destroy(window);
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
