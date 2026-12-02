#include "types.h"

#pragma opt_strength_reduction off
s32 MenuWidget_FindPackedChoiceIndexByType(u8 *choiceTable, u32 choiceType)
{
    s32 i = 0;
    goto cond;
body:
    if (choiceType == (u32)((choiceTable + 2 + i * 6)[0] << 24) >> 25) {
        return i;
    }
    i++;
cond:
    if (i < *(volatile u8 *)choiceTable) goto body;
    return -1;
}
