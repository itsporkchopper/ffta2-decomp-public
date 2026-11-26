#include "types.h"

extern void MenuWidget_UpdateEntryPanelImages(u8 *a, s32 b);
extern void MenuWidget_UpdateEntryPanelTextAndNumbers(u8 *a, s32 b);

void func_ov007_021391fc(u8 *a)
{
    MenuWidget_UpdateEntryPanelImages(a, 1);
    MenuWidget_UpdateEntryPanelTextAndNumbers(a, 1);
}
