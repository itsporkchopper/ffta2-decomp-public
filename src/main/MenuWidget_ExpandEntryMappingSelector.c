#include "types.h"
extern u8 gMenuWidgetSavedByteChoiceCodesStorage[];
#pragma opt_strength_reduction off
u32 MenuWidget_ExpandEntryMappingSelector(u32 v, u16 *out)
{
    s32 i;
    if (v == 0xfe) {
        i = 0;
        goto c;
b:
        out[i] = gMenuWidgetSavedByteChoiceCodesStorage[i];
        i++;
c:
        if (i < 6) goto b;
        return 6;
    }
    out[0] = v;
    return 1;
}
