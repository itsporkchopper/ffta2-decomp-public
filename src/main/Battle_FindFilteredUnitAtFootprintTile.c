#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
extern u32 *Battle_GetUnitTable(void);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern s32 Unit_PassesObserverHiddenStateFilter(u32 a, u32 b);
extern s32 Unit_GetFootprintTiles(u8 *buf, u32 a, u32 b, u8 c);
static inline BOOL isz(u32 o, u32 n) { return Unit_GetProperty(o, n) == 0; }
static inline BOOL hasf(u32 o, u32 n, u32 m) { return (Unit_GetProperty(o, n) & m) != 0; }
u32 Battle_FindFilteredUnitAtFootprintTile(u32 self, u32 a, u32 b, u32 c, u8 e)
{
    u8 buf[20];
    s32 i;
    s32 n;
    s32 j;
    u32 *p;
    p = Battle_GetUnitTable();
    i = 0;
    goto ocond;
obody:
    if (*p == 0) goto onext;
    if (isz(*p, 6)) goto onext;
    if (hasf(*p, 8, 0x20)) goto onext;
    if (Unit_PassesObserverHiddenStateFilter(self, *p) == 0) goto onext;
    if (self == *p) n = Unit_GetFootprintTiles(buf, *p, c, *(volatile u8 *)&e);
    else n = Unit_GetFootprintTiles(buf, *p, 0xff, 0xff);
    j = 0;
    goto icond;
ibody:
    if (a == buf[j * 2] && b == (buf + 1)[j * 2]) return *p;
    j++;
icond:
    if (j < n) goto ibody;
onext:
    i++;
    p++;
ocond:
    if (i < 0x12) goto obody;
    return 0;
}
