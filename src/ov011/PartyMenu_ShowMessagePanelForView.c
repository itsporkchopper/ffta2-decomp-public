#include "party_menu.h"

extern void UiTextPanel_Show(s32, s32, s32, s32);

void PartyMenu_ShowMessagePanelForView(PartyMenuListWindow *self, u32 v, s32 x) {
    if (self->context->viewCode != v) {
        return;
    }
    UiTextPanel_Show(0, 0x22, x, 1);
}
