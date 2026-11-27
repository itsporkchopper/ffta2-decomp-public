#include "types.h"
extern void EventScript_NoOpHookForOpcode31(u32, u32, s32);
s32 EventScript_Op31NoOp(void *o, u8 *p)
{
    EventScript_NoOpHookForOpcode31(p[2], p[3], -1);
    return 0x10;
}
