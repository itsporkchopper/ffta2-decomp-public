#include "types.h"
extern void EventScript_Enqueue(s32);
s32 func_0209d324(void *o, u8 *p)
{
    EventScript_Enqueue((s16)(p[2] | (p[3] << 8)));
    return 0x10;
}
