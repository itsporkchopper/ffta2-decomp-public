#include "types.h"
extern u32 Unit_GetProperty(void *a, s32 b);
static inline BOOL tst(void *p) { return (Unit_GetProperty(p, 8) & 1) != 0; }
void Unit_ClearBattlePlacementState(u8 *o)
{
    u8 *r;
    *(s16 *)(o + 0x34) = 0;
    if (tst(o)) return;
    r = (u8 *)Unit_GetProperty(o, 1);
    r[9] = 0xff;
    r[8] = 0xff;
}
