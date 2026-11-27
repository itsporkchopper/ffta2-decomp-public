#include "types.h"

extern u32 Unit_GetProperty(void *, s32);
extern u32 BattleSlot_GetProperty(void *, s32);

static inline BOOL z6(void *o) { return Unit_GetProperty(o, 6) == 0; }
static inline BOOL t20(void *o) { return (Unit_GetProperty(o, 8) & 0x20) != 0; }
static inline BOOL t1000(void *o) { return (Unit_GetProperty(o, 8) & 0x1000) != 0; }

void Unit_GetReplacementChanceAndStockRecordId(void *a, u8 *p1, u8 *p2)
{
    s32 fl;
    void *o;
    if (z6(a)) return;
    fl = 0;
    if (t20(a)) {
        if (t1000(a)) fl = 1;
    }
    if (fl == 0) return;
    o = (void *)Unit_GetProperty(a, 1);
    if (o == 0) return;
    if (p1 != 0) {
        *p1 = BattleSlot_GetProperty(o, 0x36);
    }
    if (p2 == 0) return;
    *p2 = BattleSlot_GetProperty(o, 0x37);
}
