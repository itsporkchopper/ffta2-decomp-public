#include "types.h"

s32 BattleVisual_SelectItemEffectSequenceIndex(s32 x)
{
    switch (x) {
    case 0:
        return 1;
    case 2:
        return 3;
    default:
        return 2;
    }
}
