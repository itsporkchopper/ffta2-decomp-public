#include "menu_widget_list_preset.h"
#include "types.h"

extern u32 MenuWidget_GetListPresetViewCount(u32 i);

u32 MenuWidget_GetListPresetView(u32 presetIndex, u32 viewIndex)
{
    if (viewIndex >= MenuWidget_GetListPresetViewCount(presetIndex)) {
        return 0;
    }
    return gMenuWidgetListPresetVisibleRowCountBase[presetIndex].views[viewIndex];
}
