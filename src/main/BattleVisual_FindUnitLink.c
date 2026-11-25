#include "types.h"

typedef struct N { u32 pad[4]; u32 f10; } N;

extern u32 func_0207b998(void *a);
extern u32 func_0207b9a0(void *a, void *b);
extern u32 func_0207b9b0(void *a);

N *BattleVisual_FindUnitLink(void *a, u32 id, s32 skip) {
    s32 i = 0;
    N *p = (N *)func_0207b998(a);
    goto cond;
body:
    if (i >= skip) {
        if (p->f10 == id) return p;
    }
    p = (N *)func_0207b9a0(a, p);
    i++;
cond:
    if (p != 0) goto body;
    if (skip != 0) {
        return BattleVisual_FindUnitLink(a, id, 0);
    }
    p = (N *)func_0207b9b0(a);
    if (p != 0) {
        if (p->f10 == id) return p;
    }
    return 0;
}
