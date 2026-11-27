#include "types.h"

typedef struct { u8 pad[0x24]; s32 f24; } G;
extern G *gBattleCurrentUnitAiRuntime;
extern s32 Unit_GetProperty(void *, s32);
extern u32 abs(s32);

s32 UnitSort_CompareAsEqualForMeanPrimaryResourceMode(void **a)
{
    G *g = gBattleCurrentUnitAiRuntime;
    void *p = *a;
    u32 x, y;
    x = abs(g->f24 - Unit_GetProperty(p, 0x1d));
    y = abs(g->f24 - Unit_GetProperty(p, 0x1d));
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}
