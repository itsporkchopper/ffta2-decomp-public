#include "menu_widget_display_presets.h"

extern u32 MenuWidget_GetCompositePageCount(u32 tableIndex);

u32 MenuWidget_GetCompositePageView(u32 tableIndex, u32 pageIndex)
{
    if (pageIndex >= MenuWidget_GetCompositePageCount(tableIndex)) {
        return 5;
    }
    return gMenuWidgetCompositePageCountBase[tableIndex].pageViews[pageIndex];
}
