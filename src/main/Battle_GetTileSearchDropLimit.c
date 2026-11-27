#include "types.h"
typedef struct { u8 f0; u8 f1; s8 f2; s8 f3; } S;
s32 Battle_GetTileSearchDropLimit(S *s)
{
    u32 a = s->f1;
    s32 r = s->f3;
    if (a == 5) r = 0xff;
    return r;
}
