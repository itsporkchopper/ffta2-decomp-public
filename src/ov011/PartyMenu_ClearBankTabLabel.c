#include "types.h"

extern void *UiElement_FindById(void *, s32);
extern void UiText_Clear(void *);

s32 PartyMenu_ClearBankTabLabel(u8 *self) {
    UiText_Clear(UiElement_FindById(self + 0x24, 0x1f));
    return 0;
}
