#include "menu_widget_display_presets.h"

u32 MenuWidget_GetCompositePageCount(u32 menuKind)
{
    if (menuKind >= 10) {
        return 0;
    }
    return gMenuWidgetCompositePageCountBase[menuKind].pageCount;
}
