#include "types.h"

typedef struct O {
    u32 id;
    s16 h4;
    u8 b6, b7, b8, b9, ba;
} O;

extern s32 Unit_GetProperty(u32 a, s32 b);

static inline s32 chk(u32 id)
{
    return (Unit_GetProperty(id, 8) & 0x20) != 0;
}

void Battle_ConsumeUnitOrderReadiness(O *o, s32 d)
{
    s32 v;
    if (o->ba != 0) {
        o->ba = 0;
    } else if (o->b9 != 0) {
        o->b9 = 0;
    }
    if (chk(o->id)) v = o->h4 - 100;
    else v = o->h4 - d;
    if (v < 0) v = 0;
    o->h4 = v;
}
