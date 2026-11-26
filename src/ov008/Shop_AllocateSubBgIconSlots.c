#include "types.h"

extern u32 data_ov008_02139b54[];
extern u32 SubBgChar_AllocBytes(u32 a, u32 b);

void Shop_AllocateSubBgIconSlots(void)
{
    s32 i = 0;
    goto cond;
body:
    data_ov008_02139b54[i] = SubBgChar_AllocBytes(1, 0x80);
    i++;
cond:
    if (i < 3) goto body;
}
