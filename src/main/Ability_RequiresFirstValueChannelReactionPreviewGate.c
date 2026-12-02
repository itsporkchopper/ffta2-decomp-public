#include "types.h"
BOOL Ability_RequiresFirstValueChannelReactionPreviewGate(u32 reactionAbilityId)
{
    switch (reactionAbilityId) {
    case 0x336: case 0x337: case 0x338:
    case 0x341: case 0x342: case 0x343: case 0x344:
    case 0x346: case 0x347: case 0x348:
    case 0x34a: case 0x34b: case 0x34c:
        return 1;
    default:
        return 0;
    }
}
