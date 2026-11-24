#include "types.h"
extern void *UnitActor_GetUnit(void *p);
extern u32 Unit_GetProperty(void *p, s32 n);
typedef struct N { struct N *next; u8 p[0x60]; u32 f64; } N;
typedef struct { u8 q[0x5a0]; N *f5a0; u32 f5a4; u32 f5a8; u8 *f5ac; } S;
typedef struct { u8 p[0x2000]; S s; } A;

#pragma opt_strength_reduction off
BOOL UnitActor_IsPolygonIdInUse(A *a, u32 id)
{
    N *n = a->s.f5a0;
    u8 *base;
    s32 i;
    goto c1;
b1:
    {
        BOOL b = (Unit_GetProperty(UnitActor_GetUnit(n), 8) & 0x20) != 0;
        if (b == 0 && n->f64 == id) return 1;
        n = n->next;
    }
c1:
    if (n != 0) goto b1;
    if (a->s.f5ac != 0) {
        base = a->s.f5ac + 0x48;
        i = 0;
        goto c2;
b2:
        {
            u32 v = *(u32 *)(base + i * 0x54);
            if (v != 0 && id == v) return 1;
            i++;
        }
c2:
        if (i < 5) goto b2;
    }
    return 0;
}
