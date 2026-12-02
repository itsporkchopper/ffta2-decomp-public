#include "types.h"

typedef struct UiTextPanelHideAccess {
    u8 pad0[0x88];
    s32 f88_0 : 16;
    s32 touchEnabled : 1;
    s32 inactive : 1;
    s32 f88_18 : 1;
} UiTextPanelHideAccess;

extern void UiObj_SetVisible(UiTextPanelHideAccess *object, s32 visibilityValue);
extern void UiObj_HideTree(UiTextPanelHideAccess *treeCursor);
extern void UiTextPanel_ClearText(UiTextPanelHideAccess *panel);

void UiTextPanel_Hide(UiTextPanelHideAccess *panel, s32 deactivate)
{
    if (panel == 0) return;
    if (panel->inactive != 0) return;
    if (deactivate != 0) {
        UiObj_SetVisible(panel, 0);
        UiObj_HideTree(panel);
        UiTextPanel_ClearText(panel);
        panel->inactive = 1;
        panel->f88_18 = 0;
    } else {
        UiObj_HideTree(panel);
    }
    panel->touchEnabled = 0;
}
