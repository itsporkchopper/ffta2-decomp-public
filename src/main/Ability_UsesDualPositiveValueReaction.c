#include "types.h"
BOOL Ability_UsesDualPositiveValueReaction(u32 reactionAbilityId)
{
    switch (reactionAbilityId) {
    case 0x345: return 1;
    default: return 0;
    }
}
