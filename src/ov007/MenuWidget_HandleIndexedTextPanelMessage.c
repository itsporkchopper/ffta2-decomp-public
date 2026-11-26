#include "types.h"

extern void MenuWidget_UpdateIndexedTextPanel(void *p, u32 i);
extern void UiObj_ShowTree(void *p);
extern void UiObj_HideTree(void *p);
extern void UiObj_Destroy(void *p);
extern void Stub_ReturnZero(void *p, u32 q);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern void UiTextPanel_HideById(u32 a);

typedef struct { u32 pad[0x20]; u32 f0 : 1; s32 f1 : 1; u32 f2 : 1; u32 f3 : 1; s32 f4 : 1; } MenuWidgetIndexedTextPanelView;

u32 MenuWidget_HandleIndexedTextPanelMessage(MenuWidgetIndexedTextPanelView *window, u32 *message)
{
    switch (message[0]) {
    case 1: {
        u8 *initArgs = (u8 *)message[1];
        *(u32 *)((u8 *)window + 0x80) = 0;
        ((u8 *)window)[0x7c] = 3;
        ((u8 *)window)[0x84] = initArgs[0];
        UiTextPanel_Show(1, 0x63, 0x4274, 0);
        MenuWidget_UpdateIndexedTextPanel(window, ((u8 *)window)[0x84]);
        UiObj_ShowTree(window);
        break;
    }
    case 5:
        window->f0 = 1;
        break;
    case 4:
        UiTextPanel_HideById(0x63);
        break;
    case 8:
        if (window->f1) {
            UiObj_HideTree(window);
            window->f1 = 0;
        }
        break;
    case 6:
        window->f3 = 1;
        if (window->f4) {
            UiObj_Destroy(window);
        }
        break;
    default:
        Stub_ReturnZero(window, 0);
        return;
    }
    return 0;
}
