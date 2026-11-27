#include "types.h"

typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x23]; u8 b3d; u8 b3e; } P;

extern void *Unit_GetProperty(void *, s32);

static inline BOOL z(void *a)
{
    return Unit_GetProperty(a, 6) == 0;
}

void Battle_SetUnitAiProgramOverride(void *a, u8 b, u8 c)
{
    P *p;
    if (a == 0) return;
    if (a != 0) {
        if (z(a)) return;
    }
    p = Unit_GetProperty(a, 1);
    if (p == 0) return;
    p->b3d = b;
    p->b3e = c;
    if (p->h18 != 0x27) {
        p->h18 = 0x25;
    }
}
