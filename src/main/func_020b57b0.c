#include "types.h"

extern void *func_020b546c(s32 id);
extern u32 BattleSlot_GetProperty(void *r, s32 id);

u32 func_020b57b0(s32 id)
{
    return BattleSlot_GetProperty(func_020b546c(id), 0x4a);
}
