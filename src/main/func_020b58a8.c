#include "types.h"

extern void *func_020b5874(s32 id);
extern u32 BattleSlot_GetProperty(void *r, s32 id);

u32 func_020b58a8(s32 id)
{
    return BattleSlot_GetProperty(func_020b5874(id), 0x4a);
}
