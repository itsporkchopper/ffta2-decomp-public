#include "types.h"

extern s32 UiTextPanel_GetStateById(s32);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern void UiTextPanel_SetPaletteFlashEnabledById(s32, s32);

void PartyMenu_ShowListMessagePanel(s32 a, s32 b) {
    if (UiTextPanel_GetStateById(0x24) == 4) {
        return;
    }
    if (b == 0) {
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(0, 0x24, 0x23de, 1);
    } else {
        UiTextPanel_Show(1, 0x24, 0x23d6, 0);
    }
    UiTextPanel_SetPaletteFlashEnabledById(0x24, 0);
}
