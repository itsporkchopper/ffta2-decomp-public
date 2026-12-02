#include "menu_widget_kinds.h"

typedef struct MenuWidgetTextPanelHostInitArgs { u16 messageId; u16 pad; u32 visible; } MenuWidgetTextPanelHostInitArgs;
typedef struct MenuWidgetTransitionStorage { u16 v[8]; } MenuWidgetTransitionStorage;

extern MenuWidgetTransitionStorage gMenuWidgetTextPanelHostTransitionStorage;
extern void UiTextPanel_Show(u32 groupSelector, u32 panelId, u32 messageId, u32 verticalSlotIndex);
extern void UiTextPanel_HideById(u32 panelId);
extern void MenuWidget_SetTextPanelHostMessage(MenuWidgetTextPanelHost *host, u32 messageId);
extern void MenuWidget_SetTextPanelHostVisibility(MenuWidgetTextPanelHost *host, u32 visible);
extern void UiObj_ConfigureTransitions(MenuWidgetTextPanelHost *object, MenuWidgetTransitionStorage *descriptors);
extern void UiObj_ShowTree(MenuWidgetTextPanelHost *treeCursor);
extern void UiObj_Destroy(MenuWidgetTextPanelHost *object);
extern void UiObj_HideTree(MenuWidgetTextPanelHost *treeCursor);
extern s32 Stub_ReturnZero(MenuWidgetTextPanelHost *p, u32 v);

s32 MenuWidget_HandleTextPanelHostMessage(MenuWidgetTextPanelHost *object, u32 *message)
{
    MenuWidgetTextPanelHostFlags *lifecycleFlags = &object->flags;
    switch (message[0]) {
    case 1: {
        MenuWidgetTextPanelHostInitArgs *initArgs = (MenuWidgetTextPanelHostInitArgs *)message[1];
        MenuWidgetTransitionStorage transitions;
        object->kind = MENU_WIDGET_KIND_TEXT_PANEL_HOST;
        object->lifecycleWord = 0;
        UiTextPanel_Show(0, 0x70, 0x233b, 0);
        MenuWidget_SetTextPanelHostMessage(object, initArgs->messageId);
        MenuWidget_SetTextPanelHostVisibility(object, initArgs->visible);
        transitions = gMenuWidgetTextPanelHostTransitionStorage;
        UiObj_ConfigureTransitions(object, &transitions);
        UiObj_ShowTree(object);
        break;
    }
    case 5:
        lifecycleFlags->ready = 1;
        break;
    case 8:
        if (lifecycleFlags->closeRequested) {
            UiObj_HideTree(object);
            lifecycleFlags->closeRequested = 0;
            if (lifecycleFlags->hidden) {
                MenuWidgetTextPanelHostFlags *g = &object->flags;
                g->closed = 1;
                if (g->destroyWhenClosed) {
                    UiObj_Destroy(object);
                }
            }
        }
        break;
    case 4:
        UiTextPanel_HideById(0x70);
        break;
    case 6:
        lifecycleFlags->closed = 1;
        if (lifecycleFlags->destroyWhenClosed) {
            UiObj_Destroy(object);
        }
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
