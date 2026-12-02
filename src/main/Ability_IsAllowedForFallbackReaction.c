#include "types.h"
s32 Ability_IsAllowedForFallbackReaction(s32 reactionAbilityId){ switch (reactionAbilityId) { case 0x33b: case 0x33e: case 0x345: return 0; } return 1; }
