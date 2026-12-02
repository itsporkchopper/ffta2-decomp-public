#include "ui_object.h"

typedef struct {
    u8 pad0[0x21c];
    s32 lo : 20;
    s32 f20 : 1;
    s32 f21 : 1;
} PartyMenuAbilityLabelAccess;

extern void *UiElement_FindById(void *, s32);
extern void UiText_Clear(void *);

s32 PartyMenu_ClearAbilityListLabel(PartyMenuAbilityLabelAccess *self) {
    if (self->f21) {
        void *labelElement;
        if (self->f20) {
            labelElement = UiElement_FindById(&((UiObj *)self)->elementStorage, 0x15);
        } else {
            labelElement = UiElement_FindById(&((UiObj *)self)->elementStorage, 0x10);
        }
        UiText_Clear(labelElement);
    }
    return 0;
}
