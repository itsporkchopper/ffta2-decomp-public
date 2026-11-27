#include "types.h"

extern u8 gMenuWidgetChoiceAvailabilityTypeOrder[];
extern BOOL MenuWidget_BuildPackedChoiceAvailabilityRecord(u32 a, u8 *b);

#pragma opt_strength_reduction off
void MenuWidget_BuildPackedChoiceAvailabilityList(u8 *p)
{
    u8 *q = p + 2;
    u8 *t = gMenuWidgetChoiceAvailabilityTypeOrder;
    s32 i = 0;
    p[0] = 0;
    goto cond;
body:
    if (MenuWidget_BuildPackedChoiceAvailabilityRecord(t[i], q + p[0] * 6)) {
        p[0]++;
    }
    i++;
cond:
    if (i < 5) goto body;
}
