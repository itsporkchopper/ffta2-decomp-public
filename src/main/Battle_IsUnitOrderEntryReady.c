#include "types.h"

typedef struct O {
    u32 id;
    s16 h4;
    u8 b6, b7, b8, b9, ba;
} O;

s32 Battle_IsUnitOrderEntryReady(O *o)
{
    if (o->ba != 0) return 1;
    if (o->b9 != 0) return 1;
    return o->h4 >= 100;
}
