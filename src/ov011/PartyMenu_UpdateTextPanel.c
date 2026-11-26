#include "types.h"

typedef struct {
    u8 pad0[0x620];
    s32 pad : 8;
    s32 f9 : 1;
} Self;

extern s32 UiTextPanel_GetStateById(s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);

void PartyMenu_UpdateTextPanel(Self *self) {
    if (UiTextPanel_GetStateById(0x23) != 4) {
        UiTextPanel_Show(0, 0x23, 0x23bf, 0);
    }
    if (self->f9) {
        UiTextPanel_SetNormalBrightnessById(0x23, 0);
    } else {
        UiTextPanel_SetNormalBrightnessById(0x23, 1);
    }
}
