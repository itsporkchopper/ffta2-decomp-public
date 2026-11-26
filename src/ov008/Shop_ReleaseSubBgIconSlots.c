#include "types.h"

extern u32 data_ov008_02139b54[];
extern void func_020a2190(u32 a, u32 b);

void Shop_ReleaseSubBgIconSlots(void)
{
    s32 i = 0;
    goto cond;
body:
    func_020a2190(1, data_ov008_02139b54[i]);
    data_ov008_02139b54[i] = -1;
    i++;
cond:
    if (i < 3) goto body;
}
