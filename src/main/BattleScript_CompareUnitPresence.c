#include "types.h"
s32 BattleScript_CompareUnitPresence(s32 *leftEntry, s32 *rightEntry)
{
    s32 leftUnit = *leftEntry;
    s32 rightUnit = *rightEntry;
    if (leftUnit == rightUnit) return 0;
    if (leftUnit == 0) return 1;
    return -(rightUnit == 0);
}
