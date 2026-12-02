#include "menu_widget_list_preset.h"
#include "types.h"
u8 MenuWidget_GetListPresetVisibleRowCount(u32 presetIndex)
{
    if (presetIndex >= 6) return 0;
    return gMenuWidgetListPresetVisibleRowCountBase[presetIndex].visibleRowCount;
}
