#include "types.h"
typedef struct N N;
extern N *Battle_GetPrimaryActionUnitList(u32 a);
extern N *Battle_GetNextActionUnitEntry(u32 a, N *n);
extern u32 Battle_ResolveResultNodeIterationUnit(N *a, N *b, u32 c);
extern s32 Battle_FindUnitSlot(u32 a);
extern s32 Battle_FindFirstOccupiedUnitSlot(void);
s32 Battle_FindFirstResultUnitSlot(u32 a, u32 b)
{
    N *n;
    u32 r;
    if (a != 0) {
        Battle_GetPrimaryActionUnitList(a);
        n = Battle_GetPrimaryActionUnitList(a);
        goto cond;
    body:
        r = Battle_ResolveResultNodeIterationUnit(0, n, b);
        if (r != 0) {
            return Battle_FindUnitSlot(r);
        }
        n = Battle_GetNextActionUnitEntry(a, n);
    cond:
        if (n != 0) goto body;
        return -1;
    }
    return Battle_FindFirstOccupiedUnitSlot();
}
