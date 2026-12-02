#include "menu_widget_list_preset.h"
#include "types.h"

extern u32 MenuWidget_GetTextChoiceCount(u32 presetIndex);

u32 MenuWidget_GetListPresetCode(u32 presetIndex, u32 codeIndex)
{
    if (codeIndex >= MenuWidget_GetTextChoiceCount(presetIndex)) {
        return 0xb;
    }
    return gMenuWidgetListPresetVisibleRowCountBase[presetIndex].recordTypes[codeIndex];
}
