#include "types.h"
typedef struct N { struct N *next; } N;
extern u8 *Battle_GetContext(void);
extern void *UnitActor_GetUnit(N *n);
extern u32 Unit_GetProperty(void *e, s32 i);
extern s32 Unit_TestFlagSafe(void *e, s32 i);
extern s32 Unit_TestFlag(void *e, s32 i);

static inline BOOL fl(void *e, u32 m)
{
    return (Unit_GetProperty(e, 8) & m) != 0;
}

#pragma opt_loop_invariants off
s32 BattleScript_CollectFilteredUnits(void **out, u32 m)
{
    void *e;
    N *p;
    s32 n;
    n = 0;
    p = *(N **)(Battle_GetContext() + 0xc358);
    goto c;
b:
    e = UnitActor_GetUnit(p);
    if (fl(e, 0x20) && (m & 4) == 0) goto nx;
    if (Unit_TestFlagSafe(e, 1) != 0 && (m & 8) == 0) goto nx;
    if (Unit_TestFlagSafe(e, 2) != 0 && (m & 0x10) == 0) goto nx;
    if (fl(e, 1) && (m & 1) == 0) goto nx;
    if (!fl(e, 1) && (m & 2) == 0) goto nx;
    if (Unit_TestFlag(e, 0xe) != 0 && (m & 0x20) == 0) goto nx;
    if (out != 0) {
        out[n] = e;
    }
    n++;
nx:
    p = p->next;
c:
    if (p != 0) goto b;
    return n;
}
