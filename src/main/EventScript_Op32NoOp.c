#include "types.h"
extern void EventScript_NoOpHookForOpcode32(u32, u32);
s32 EventScript_Op32NoOp(void *o, u8 *p)
{
    EventScript_NoOpHookForOpcode32(p[2], p[3]);
    return 0x10;
}
