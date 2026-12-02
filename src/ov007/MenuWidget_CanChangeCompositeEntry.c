#include "menu_widget_kinds.h"

u32 MenuWidget_CanChangeCompositeEntry(MenuWidgetCompositeMenu *compositeMenu)
{
    if (compositeMenu == 0) return 0;
    if (compositeMenu->widget.kind != MENU_WIDGET_KIND_COMPOSITE_MENU) return 0;
    if (compositeMenu->widget.lifecycleFlags.ready == 0 || compositeMenu->flags.hitRegionEnabled == 0) return 0;
    if (compositeMenu->choiceWindow != 0) return 0;
    if (compositeMenu->choiceDelayCounter != 0) return 0;
    if (compositeMenu->flags.contentRefreshPending != 0 || compositeMenu->widget.lifecycleFlags.closeRequested != 0 || compositeMenu->flags.childrenClosePending != 0) return 0;
    return 1;
}
