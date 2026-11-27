#include "types.h"

extern struct { u8 pad[0x14]; u32 f14; } gItemInfoState;
extern u32 Unit_GetProperty(u32 a, u32 b);

u32 ItemInfo_GetUnitStatsIconIndex(void)
{
    u32 r = Unit_GetProperty(gItemInfoState.f14, 5);
    if (r >= 1 && r <= 7) return r - 1;
    return 7;
}
