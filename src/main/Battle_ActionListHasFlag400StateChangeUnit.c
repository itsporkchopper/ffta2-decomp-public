#include "types.h"
typedef struct { u8 pad[0x10]; void *f10; } N;
typedef struct { u8 pad[0x35]; u8 f35; } M;
extern M *func_0207b980(void *);
extern M *func_0207b990(void *, M *);
extern N *func_0207b998(M *);
extern N *func_0207b9a0(M *, N *);
extern s32 Unit_GetProperty(void *, s32);
static inline BOOL has(void *p) { return (Unit_GetProperty(p, 8) & 0x400) != 0; }
s32 Battle_ActionListHasFlag400StateChangeUnit(void *list)
{
    M *m;
    N *n;
    m = func_0207b980(list);
    goto c1;
b1:
    if (m->f35 == 2) {
        n = func_0207b998(m);
        goto c2;
b2:
        if (has(n->f10) != 0) return 1;
        n = func_0207b9a0(m, n);
c2:
        if (n != 0) goto b2;
    }
    m = func_0207b990(list, m);
c1:
    if (m != 0) goto b1;
    return 0;
}
