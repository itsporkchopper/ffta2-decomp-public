#include "types.h"
#pragma opt_strength_reduction off
extern u32 SaveData_GetByteVariable(u32 v);
extern const u8 gMenuWidgetSavedByteChoiceCodesStorage[];
s32 MenuWidget_EvaluateSavedByteChoices(u32 *tab, s32 cnt)
{
    s32 i;
    s32 f = 0;
    u32 r;
    if (tab == 0) return 2;
    r = SaveData_GetByteVariable(0x15);
    i = 0;
    goto cond;
body:
    if (tab[i] != 0) {
        if (r == gMenuWidgetSavedByteChoiceCodesStorage[i]) return 1;
        f = 1;
    }
    i++;
cond:
    if (i < cnt) goto body;
    if (f != 0) return 0;
    return 2;
}
