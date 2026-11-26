#include "types.h"

typedef struct {
    u8 f[10];
} MenuWidgetListPresetStrideAccess;
extern MenuWidgetListPresetStrideAccess gMenuWidgetListPresetFirstRecordType[];
extern u32 MenuWidget_GetTextChoiceCount(u32 i);

u32 MenuWidget_GetListPresetCode(u32 presetIndex, u32 codeIndex)
{
    if (codeIndex >= MenuWidget_GetTextChoiceCount(presetIndex)) {
        return 0xb;
    }
    return gMenuWidgetListPresetFirstRecordType[presetIndex].f[codeIndex];
}
