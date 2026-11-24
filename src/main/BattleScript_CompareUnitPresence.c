#include "types.h"
s32 BattleScript_CompareUnitPresence(s32 *a, s32 *b)
{
    s32 x = *a;
    s32 y = *b;
    if (x == y) return 0;
    if (x == 0) return 1;
    return -(y == 0);
}
