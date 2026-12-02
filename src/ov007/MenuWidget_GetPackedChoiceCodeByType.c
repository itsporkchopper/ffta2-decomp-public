#include "types.h"

#pragma opt_strength_reduction off
u16 MenuWidget_GetPackedChoiceCodeByType(u8 *choiceTable, u32 choiceType)
{
    s32 i = 0;
    u8 *q;
    goto cond;
body:
    q = choiceTable + i * 6;
    if (choiceType == (u32)(q[2] << 24) >> 25) {
        return *(u16 *)(q + 4);
    }
    i++;
cond:
    if (i < *(volatile u8 *)choiceTable) goto body;
    return 0xffff;
}
