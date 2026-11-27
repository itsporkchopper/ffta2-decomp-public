#include "types.h"
extern void Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpDeferSelectedUnitRemovalUntilQueuesEmpty(u8 *o, u8 *p)
{
    *(u32 *)(o + 0x1c) = (u32)Battle_AreResourceAndActorQueuesEmpty;
    o[0xc] = p[2];
    return 0x1e;
}
