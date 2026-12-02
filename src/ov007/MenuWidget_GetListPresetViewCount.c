#include "menu_widget_list_preset.h"
#include "types.h"


u32 MenuWidget_GetListPresetViewCount(u32 i)
{
    if (i >= 6) {
        return 0;
    }
    return gMenuWidgetListPresetVisibleRowCountBase[i].viewCount;
}
