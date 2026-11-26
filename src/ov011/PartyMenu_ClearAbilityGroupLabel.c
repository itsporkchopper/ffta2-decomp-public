#include "types.h"

typedef struct {
    u8 pad0[0x24];
    u8 x24[0x21c - 0x24];
    s32 pad21c : 21;
    s32 f21 : 1;
} PartyMenuAbilityGroupLabelAccess;

extern u8 *UiElement_FindById(void *, s32);
extern void UiText_Clear(void *);

s32 PartyMenu_ClearAbilityGroupLabel(PartyMenuAbilityGroupLabelAccess *self) {
    if (self->f21) {
        UiText_Clear(UiElement_FindById(self->x24, 0x10));
    }
    return 0;
}
