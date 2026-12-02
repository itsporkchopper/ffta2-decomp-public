#include "battle_action.h"

s32 BattleVisual_UsesReactionAbilityPresentation(BattleActionResult *actionContext)
{
    if (actionContext->actionResultFlags & 1) {
        switch (actionContext->reactionAbilityId) {
        case 0x336: case 0x337: case 0x338:
        case 0x341: case 0x343: case 0x344: case 0x346: case 0x348:
        case 0x34a: case 0x34b: case 0x34c:
            return 1;
        case 0x339: case 0x33a: case 0x33b: case 0x33c: case 0x33d: case 0x33e: case 0x33f: case 0x340:
        case 0x342: case 0x345: case 0x347: case 0x349:
            break;
        }
    }
    return 0;
}
