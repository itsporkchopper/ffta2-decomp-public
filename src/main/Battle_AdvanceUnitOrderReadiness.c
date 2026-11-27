#include "types.h"

typedef struct O {
    u32 id;
    s16 h4;
} O;

extern s32 func_02060f18(O *o);
extern u8 *Unit_GetProperty(u32 a, s32 b);

void Battle_AdvanceUnitOrderReadiness(O *o, s32 flag)
{
    o->h4 = o->h4 + func_02060f18(o);
    if (flag == 0) return;
    *(s16 *)(Unit_GetProperty(o->id, 1) + 0x12) = o->h4;
}
