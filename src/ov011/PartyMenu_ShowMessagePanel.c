#include "types.h"

extern s32 UiTextPanel_GetStateById(s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);

void PartyMenu_ShowMessagePanel(void *self, s32 a) {
    if (UiTextPanel_GetStateById(0x26) == 4) {
        return;
    }
    UiTextPanel_Show(0, 0x26, 0x23df, a);
}
