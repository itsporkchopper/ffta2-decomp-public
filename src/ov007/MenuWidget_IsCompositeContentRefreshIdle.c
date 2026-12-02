#include "menu_widget_kinds.h"
u32 MenuWidget_IsCompositeContentRefreshIdle(MenuWidgetCompositeMenu *compositeMenu)
{
    if (compositeMenu == 0) return 0;
    if (compositeMenu->widget.kind != MENU_WIDGET_KIND_COMPOSITE_MENU) return 0;
    return compositeMenu->flags.contentRefreshPending == 0;
}
