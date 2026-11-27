#include "types.h"
extern u32 EfxElement_UpdateCommonState();
extern void EfxElement_UpdatePositionHistoryAndChannels(u32);
u32 EfxElement_UpdateRibbonSegments(u32 a)
{
    u32 r = EfxElement_UpdateCommonState();
    if (r == 0) return r;
    EfxElement_UpdatePositionHistoryAndChannels(a);
    return r;
}
