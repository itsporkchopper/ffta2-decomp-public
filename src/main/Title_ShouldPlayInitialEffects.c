#include "types.h"

extern s8 gTitleInitialEffectsSkipped;

BOOL Title_ShouldPlayInitialEffects(void)
{
    return gTitleInitialEffectsSkipped == 0;
}
