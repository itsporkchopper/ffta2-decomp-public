#include "types.h"

extern s32 UiTextPanel_GetStateById(s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern void UiTextPanel_SetPaletteFlashEnabledById(s32, s32);

void PartyMenu_ShowBankedItemMessagePanel(void) {
    if (UiTextPanel_GetStateById(0x49) == 4) {
        return;
    }
    UiTextPanel_Show(1, 0x49, 0x23c3, 0);
    UiTextPanel_SetPaletteFlashEnabledById(0x49, 0);
}
