#include "types.h"
#pragma opt_propagation off
u32 MenuWidget_FindPackedChoiceType(u8 *choiceTable, u32 choiceType)
{
    u8 *choiceRecords;
    u8 i;
    if (choiceType >= 5) {
        return 7;
    }
    i = 0;
    goto cond;
body:
    choiceRecords = choiceTable + 2;
    {
        u32 v = (u32)(choiceRecords[i * 6] << 24);
        if (choiceType == v >> 25) {
            return v >> 25;
        }
    }
    i++;
cond:
    if (i < *(volatile u8 *)choiceTable) goto body;
    return 6;
}
