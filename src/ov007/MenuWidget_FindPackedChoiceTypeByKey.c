#include "types.h"

u32 MenuWidget_FindPackedChoiceTypeByKey(u8 *choiceTable, u32 choiceKey)
{
    u8 i;
    if (choiceKey >= 6) {
        return 6;
    }
    i = 0;
    goto cond;
body:
    {
        u8 *q = choiceTable + i * 6;
        if (choiceKey == q[3]) {
            return (u32)(q[2] << 24) >> 25;
        }
    }
    i++;
cond:
    if (i < *(volatile u8 *)choiceTable) goto body;
    return 6;
}
