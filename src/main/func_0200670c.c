#include "types.h"

u32 func_0200670c(u32 v)
{
    vu16 *ime = (vu16 *)0x4000208;
    vu32 *ie = (vu32 *)0x4000210;
    u16 old = *ime;
    u32 prev;
    *ime = 0;
    prev = *ie;
    *ie = v;
    *ime;
    *ime = old;
    return prev;
}
