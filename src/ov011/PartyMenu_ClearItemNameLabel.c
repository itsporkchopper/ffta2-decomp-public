#include "ui_object.h"

extern void *UiElement_FindById(void *, s32);
extern void UiText_Clear(void *);

s32 PartyMenu_ClearItemNameLabel(u8 *self) {
    UiText_Clear(UiElement_FindById(&((UiObj *)self)->elementStorage, 0x14));
    return 0;
}
