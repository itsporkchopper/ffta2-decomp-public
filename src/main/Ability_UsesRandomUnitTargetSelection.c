#include "types.h"
BOOL Ability_UsesRandomUnitTargetSelection(u32 a)
{
    return a == 0x250 || a == 0x87;
}
