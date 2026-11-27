#include "types.h"
typedef struct { u8 pad[0x14]; s32 f14; u8 pad2[0x0e]; s16 f26; } O;
s32 Battle_CompareAiActionScoresDescending(O **a, O **b)
{
    O *x = *a;
    O *y = *b;
    if (x == y) return 0;
    if (x->f14 > y->f14) return -1;
    if (x->f14 < y->f14) return 1;
    if (x->f26 > y->f26) return -1;
    if (x->f26 < y->f26) return 1;
    return 0;
}
