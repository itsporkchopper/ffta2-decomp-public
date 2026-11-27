#include "types.h"
typedef struct { u8 pad[0x26ae]; u16 f; } A;
void UnitActorManager_AdjustUnitOrderReadinessCost(A *o, s32 d)
{
    s32 v = o->f + d;
    if (v < 0) v = 0;
    if (v > 100) v = 100;
    o->f = v;
}
