#include "types.h"

extern void UiTextPanel_SetMessageById(u32 a);

void MenuWidget_SetTextPanelHostMessage(u8 *p, s16 v)
{
    *(s16 *)(p + 0x84) = v;
    UiTextPanel_SetMessageById(0x70);
}
