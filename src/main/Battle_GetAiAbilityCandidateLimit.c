#include "types.h"
extern s32 Unit_TestFlag(u32 a, s32 b);
typedef struct { u32 u; u8 p[0x7a]; u16 h; } O;
s32 Battle_GetAiAbilityCandidateLimit(O *o)
{
    if (Unit_TestFlag(o->u, 0xa) != 0) return 1;
    if (Unit_TestFlag(o->u, 0x1e) != 0 || Unit_TestFlag(o->u, 0x1d) != 0) return 4;
    if (o->h != 0xff) return 0x20;
    return 8;
}
