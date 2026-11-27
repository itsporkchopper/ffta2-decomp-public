#include "types.h"
typedef struct { u8 pad[0x10]; void *f10; } N;
typedef struct { u8 pad[0x35]; u8 f35; } M;
extern M *Battle_GetActionResultList(void *);
extern M *Battle_GetNextActionResultNode(void *, M *);
extern N *Battle_GetPrimaryActionUnitList(M *);
extern N *Battle_GetNextActionUnitEntry(M *, N *);
extern s32 Unit_GetProperty(void *, s32);
static inline BOOL has(void *p) { return (Unit_GetProperty(p, 8) & 0x400) != 0; }
s32 Battle_ActionListHasFlag400StateChangeUnit(void *list)
{
    M *m;
    N *n;
    m = Battle_GetActionResultList(list);
    goto c1;
b1:
    if (m->f35 == 2) {
        n = Battle_GetPrimaryActionUnitList(m);
        goto c2;
b2:
        if (has(n->f10) != 0) return 1;
        n = Battle_GetNextActionUnitEntry(m, n);
c2:
        if (n != 0) goto b2;
    }
    m = Battle_GetNextActionResultNode(list, m);
c1:
    if (m != 0) goto b1;
    return 0;
}
