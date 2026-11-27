#include "types.h"

extern u8 gTitleInitialEffectsSkipped;

void Title_SkipInitialEffects(void)
{
    gTitleInitialEffectsSkipped = 1;
}
