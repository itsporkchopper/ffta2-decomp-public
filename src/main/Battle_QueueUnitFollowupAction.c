#include "types.h"
#pragma opt_lifetimes off
typedef struct N {
    struct N *f0;
    struct N *f4;
    u8 pad8[8];
    u32 f10;
    u32 f14;
    u16 h18;
    u16 h1a;
    u16 h1c;
    s16 s1e;
} N;
typedef struct { u8 pad[8]; N *f8; } G;
extern N *Battle_FindUnitFollowupAction(G *a, u32 b);
extern N *Battle_FindNextFollowupActionForSameUnit(N *n);
extern N *Battle_ReserveUnitFollowupActionRecord(G *a);
extern N *List_Append(N *a, N *b);
N *Battle_QueueUnitFollowupAction(G *a, u32 b, u32 c, u32 d, u16 e, u16 f, s16 g)
{
    N *n;
    N *t;
    N *p = 0;
    n = Battle_FindUnitFollowupAction(a, c);
    switch (d - 0x33c) {
    case 8:
    case 10:
    case 14:
    case 16:
        if (n != 0) n->s1e += g;
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 9: case 11: case 12: case 13: case 15:
    default:
        break;
    }
    if (d == 0x340) {
        if (n != 0) {
            p = n;
            t = Battle_FindNextFollowupActionForSameUnit(n);
            goto cond;
        body:
            p = t;
            t = Battle_FindNextFollowupActionForSameUnit(t);
        cond:
            if (t != 0) goto body;
        }
    } else {
        if (n != 0) return 0;
    }
    n = Battle_ReserveUnitFollowupActionRecord(a);
    n->f14 = b;
    n->f10 = c;
    n->h18 = d;
    n->h1a = e;
    n->h1c = f;
    n->s1e = g;
    if (p == 0) {
        a->f8 = List_Append(a->f8, n);
    } else {
        n->f4 = p;
        n->f0 = p->f0;
        p->f0 = n;
        if (n->f0 != 0) n->f0->f4 = n;
    }
    return n;
}
