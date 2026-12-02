#include "types.h"
BOOL Ability_UsesCurrentUnitFlagsForReactionCheck(u32 reactionAbilityId)
{
    switch (reactionAbilityId) {
    case 0x339: case 0x33a: case 0x33b: case 0x33c:
    case 0x33e: case 0x342:
    case 0x344: case 0x345: case 0x346: case 0x347:
        return 1;
    default:
        return 0;
    }
}
