#include "types.h"

extern void MenuWidget_UpdateEntryPanelImages(u8 *a, s32 b);
extern void MenuWidget_UpdateEntryPanelTextAndNumbers(u8 *a, s32 b);

void MenuWidget_RefreshEntryContentPanel(u8 *a)
{
    MenuWidget_UpdateEntryPanelImages(a, 1);
    MenuWidget_UpdateEntryPanelTextAndNumbers(a, 1);
}
