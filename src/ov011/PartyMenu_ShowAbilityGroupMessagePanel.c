#include "types.h"

extern s32 UiTextPanel_GetStateById(s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);

void PartyMenu_ShowAbilityGroupMessagePanel(void) {
    if (UiTextPanel_GetStateById(0x25) == 4) {
        return;
    }
    UiTextPanel_Show(1, 0x25, 0x23d7, 0);
}
