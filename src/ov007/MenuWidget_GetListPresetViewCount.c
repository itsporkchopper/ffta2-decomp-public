#include "types.h"

extern u8 gMenuWidgetListPresetTextVariantCountBase[];

u32 MenuWidget_GetListPresetViewCount(u32 i)
{
    if (i >= 6) {
        return 0;
    }
    return gMenuWidgetListPresetTextVariantCountBase[i * 10];
}
