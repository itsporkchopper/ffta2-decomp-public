#include "ui_object.h"

extern void *UiElement_FindById(void *elementStorage, s32 n);
extern void UiText_Clear(void *textElement);

void UiTextPanel_ClearText(u8 *panel)
{
    if (panel == 0) return;
    UiText_Clear(UiElement_FindById(&((UiObj *)panel)->elementStorage, 2));
}
