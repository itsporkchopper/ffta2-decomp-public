#include "types.h"

u32 Graphics_ExchangeDisplayLineList(u32 *displayInstance, u32 lineList)
{
    u32 old = displayInstance[3];
    displayInstance[3] = lineList;
    return old;
}
