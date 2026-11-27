#include "types.h"

u32 Graphics_ExchangeDisplayLineList(u32 *o, u32 v)
{
    u32 old = o[3];
    o[3] = v;
    return old;
}
