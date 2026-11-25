#include "types.h"

extern void *UiElement_FindById(void *p, s32 n);
extern void UiText_Clear(void *p);

void UiTextPanel_ClearText(u8 *panel)
{
    if (panel == 0) return;
    UiText_Clear(UiElement_FindById(panel + 0x24, 2));
}
