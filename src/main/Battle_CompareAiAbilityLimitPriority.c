#include "types.h"

typedef struct { u8 pad[8]; s32 f8; u8 pad2[4]; u16 h10; } K;

s32 Battle_CompareAiAbilityLimitPriority(K *a, K *b)
{
    if (a->h10 == 0x31f) return -1;
    if (b->h10 == 0x31f) return 1;
    if (a->f8 < b->f8) return -1;
    if (a->f8 > b->f8) return 1;
    return 0;
}
