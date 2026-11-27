#include "types.h"
typedef struct { u32 f0, f4, f8; } O;
BOOL BattleScript_IsRuntimeTaskAbsent(O *o)
{
    return o->f8 == 0;
}
