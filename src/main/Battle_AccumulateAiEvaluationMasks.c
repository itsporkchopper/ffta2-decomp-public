#include "types.h"
typedef struct { u8 pad[0x10]; u32 b[3]; u32 a[3]; u32 pad2; } E;
typedef struct { u8 pad[0x30]; u32 a[3]; u32 b[3]; } D;
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void Battle_AccumulateAiEvaluationMasks(D *d, E *s, s32 n)
{
    s32 i;
    u32 j;
    i = 0;
    goto c0;
b0:
    j = 0;
    goto c1;
b1:
    d->a[j] |= s[i].a[j];
    j++;
c1:
    if (j < 3) goto b1;
    j = 0;
    goto c2;
b2:
    d->b[j] |= s[i].b[j];
    j++;
c2:
    if (j < 3) goto b2;
    i++;
c0:
    if (i < n) goto b0;
}
