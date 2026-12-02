#include "menu_widget_kinds.h"

extern u8 gMenuWidgetResourceSource;
extern void MenuWidget_ApplyTextContentSaveUpdates(u32);
extern void MenuWidget_SetMessageImageFlag(u32);

void MenuWidget_ApplyCompositeEntrySaveUpdates(MenuWidgetCompositeMenu *compositeMenu)
{
    if (gMenuWidgetResourceSource != 0) return;
    switch (compositeMenu->menuKind) {
    case 0:
        MenuWidget_ApplyTextContentSaveUpdates(compositeMenu->contentId & 0xff);
        break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 8: case 9:
        return;
    case 7:
        MenuWidget_SetMessageImageFlag(compositeMenu->contentId & 0xff);
        break;
    }
}
