#include "types.h"

typedef struct { u8 pad[4]; u16 h4; u8 pad2[7]; u8 bd; u8 be; } T;
extern u32 Unit_GetProperty(void *, s32);
extern void Unit_MarkAdjacentTileFlagCodes(void *);

static inline BOOL z6(void *o) { return Unit_GetProperty(o, 6) == 0; }
static inline BOOL t20(void *o) { return (Unit_GetProperty(o, 8) & 0x20) != 0; }
static inline BOOL t1000(void *o) { return (Unit_GetProperty(o, 8) & 0x1000) != 0; }

void Unit_ConfigureReplacementTarget(void *a, u32 b, u32 c, u32 d)
{
    s32 fl;
    T *t;
    if (z6(a)) return;
    fl = 0;
    if (t20(a)) {
        if (t1000(a)) fl = 1;
    }
    if (fl == 0) return;
    t = (T *)Unit_GetProperty(a, 1);
    if (t == 0) return;
    t->bd = b;
    t->be = c;
    t->h4 = d;
    Unit_MarkAdjacentTileFlagCodes(a);
}
