#include "types.h"
extern u32 *Battle_GetUnitTable(void);
extern s32 Unit_PassesObserverHiddenStateFilter(u32 a, u32 b);
extern s32 Unit_GetProperty(u32 a, s32 b);
extern s32 func_020621f8(u32 a);
extern void Battle_AccumulateUnitInfluenceOnAiGrid(u32 *o, u32 p);
static inline BOOL chk(u32 p) { return (Unit_GetProperty(p, 8) & 0x20) != 0; }
typedef struct { u8 p[0xc]; void (*cb)(s32); } CB;
void Battle_AccumulateAiUnitInfluenceGrid(u32 *o, CB *cb)
{
    u32 p;
    s32 i;
    s32 n;
    i = n = 0;
    goto cond;
body:
    {
        p = Battle_GetUnitTable()[i];
        if (p == 0) goto next;
        if (Unit_PassesObserverHiddenStateFilter(*o, p) == 0) goto next;
        if (chk(p)) goto next;
        if (func_020621f8(p) != 0) goto next;
        if (p == *o) goto next;
        Battle_AccumulateUnitInfluenceOnAiGrid(o, p);
        n++;
        if (cb != 0 && n >= 3) {
            n = 0;
            cb->cb(1);
        }
    }
next:
    i++;
cond:
    if (i < 0x12) goto body;
}
