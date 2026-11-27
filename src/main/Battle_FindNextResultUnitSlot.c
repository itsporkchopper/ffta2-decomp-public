#include "types.h"
#pragma opt_lifetimes off
typedef struct N N;
extern N *Battle_GetPrimaryActionUnitList(u32 a);
extern N *Battle_GetNextActionUnitEntry(u32 a, N *n);
extern u32 Battle_ResolveResultNodeIterationUnit(N *a, N *b, u32 c);
extern s32 Battle_FindUnitSlot(u32 a);
extern u32 Battle_GetUnitTableEntry(u32 a);
extern s32 Battle_FindNextOccupiedUnitSlot(u32 a);
s32 Battle_FindNextResultUnitSlot(u32 a, u32 b, u32 c)
{
    u32 v;
    N *n;
    N *p;
    N *m;
    u32 r;
    if (a != 0) {
        v = Battle_GetUnitTableEntry(b);
        p = 0;
        n = Battle_GetPrimaryActionUnitList(a);
        goto cond;
    body:
        r = Battle_ResolveResultNodeIterationUnit(p, n, c);
        if (r != 0 && r == v) {
            p = n;
            m = Battle_GetNextActionUnitEntry(a, n);
            goto cond2;
        body2:
            r = Battle_ResolveResultNodeIterationUnit(p, m, c);
            if (r != 0) {
                return Battle_FindUnitSlot(r);
            }
            p = m;
            m = Battle_GetNextActionUnitEntry(a, m);
        cond2:
            if (m != 0) goto body2;
            if (m == 0) return -1;
        }
        p = n;
        n = Battle_GetNextActionUnitEntry(a, n);
    cond:
        if (n != 0) goto body;
        return -1;
    }
    return Battle_FindNextOccupiedUnitSlot(b);
}
