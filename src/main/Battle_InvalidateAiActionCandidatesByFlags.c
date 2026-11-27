#include "types.h"

typedef struct N {
    struct N *next;
    u8 pad[0x10];
    s32 f14;
    u32 f18;
} N;
typedef struct { u8 pad[4]; s16 h4; } H;

extern H *Battle_GetCurrentAiActionList(void *);
extern void Rand_GenerateScaledSignedOffsetPair(N *, s32 *, s32 *);

#pragma opt_lifetimes off
s32 Battle_InvalidateAiActionCandidatesByFlags(void *a, u32 pfl)
{
    u32 f40, fl, f2, f8, f4, f1;
    s32 vx, vy;
    N *n;
    Battle_GetCurrentAiActionList(a);
    fl = pfl;
    f4 = fl & 4;
    f8 = fl & 8;
    f1 = fl & 1;
    f2 = fl & 2;
    f40 = fl & 0x40;
    fl &= 0x10;
    goto cond;
body:
    Rand_GenerateScaledSignedOffsetPair(n, &vx, &vy);
    if (f1 != 0) {
        if (f4 != 0 && vx < 0) goto next;
        if (f8 != 0 && vy < 0) goto next;
    }
    if (f2 != 0) {
        if (f4 != 0 && vx > 0) goto next;
        if (f8 != 0 && vy > 0) goto next;
    }
    if ((n->f18 & 0x40) != 0 && fl != 0) goto next;
    if ((n->f18 & 0x80) != 0 && fl != 0) goto next;
    if ((n->f18 & 0x20) != 0 && f40 == 0) goto next;
    n->f14 = -1;
next:
    n = n->next;
cond:
    if (n != 0) goto body;
    return Battle_GetCurrentAiActionList(a)->h4;
}
