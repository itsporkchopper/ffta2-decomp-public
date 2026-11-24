#include "types.h"

extern u8 *BattleSlot_GetArray(void);
extern void *BattleSlot_GetProperty(void *p, u32 n);

u8 *func_020ba1f4(u8 *idx)
{
    u8 *p;
    u32 i;

    p = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    if (BattleSlot_GetProperty(p, 0x4a) == 0) {
        if (idx != 0) *idx = i;
        return p;
    }
    i++;
    p += 0x48;
cond:
    if ((s32)i < 0x12) goto body;
    return 0;
}
