#include "menu_widget_kinds.h"
void MenuWidget_SetContentCloseSoundEnabled(MenuWidgetContentLists *contentLists, int closeSoundEnabled)
{
    if (contentLists == 0) {
        return;
    }
    contentLists->viewFlags.closeSoundSuppressed = (closeSoundEnabled == 0);
}
