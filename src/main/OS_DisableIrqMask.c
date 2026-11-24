#include "types.h"

u32 OS_DisableIrqMask(u32 v)
{
    vu16 *ime = (vu16 *)0x4000208;
    vu32 *ie = (vu32 *)0x4000210;
    u16 old = *ime;
    u32 prev;
    *ime = 0;
    prev = *ie;
    *ie = prev & ~v;
    *ime;
    *ime = old;
    return prev;
}
