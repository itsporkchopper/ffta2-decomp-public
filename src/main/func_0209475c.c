#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern void func_0209478c();
void func_0209475c(void)
{
    u8 *p = BattleSlot_GetArray();
    s32 i = 0;
    goto cond;
body:
    func_0209478c(p);
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
