#include "types.h"

extern u8 gMenuWidgetListPresetRecordSuffixStorage[];
extern u32 MenuWidget_GetListPresetViewCount(u32 i);

u32 MenuWidget_GetListPresetView(u32 a, u32 b)
{
    if (b >= MenuWidget_GetListPresetViewCount(a)) {
        return 0;
    }
    return *(u8 *)(b + (u32)(gMenuWidgetListPresetRecordSuffixStorage + a * 10));
}
