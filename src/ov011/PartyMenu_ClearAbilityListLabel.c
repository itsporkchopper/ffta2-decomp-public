#include "types.h"

typedef struct {
    u8 pad0[0x21c];
    s32 lo : 20;
    s32 f20 : 1;
    s32 f21 : 1;
} Self;

extern void *UiElement_FindById(void *, s32);
extern void UiText_Clear(void *);

s32 PartyMenu_ClearAbilityListLabel(Self *self) {
    if (self->f21) {
        void *p;
        if (self->f20) {
            p = UiElement_FindById((u8 *)self + 0x24, 0x15);
        } else {
            p = UiElement_FindById((u8 *)self + 0x24, 0x10);
        }
        UiText_Clear(p);
    }
    return 0;
}
