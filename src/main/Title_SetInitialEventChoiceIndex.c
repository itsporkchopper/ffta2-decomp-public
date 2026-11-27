#include "types.h"

extern struct { u8 f0; u8 f1; } gTitleInitialEffectsSkipped;

void Title_SetInitialEventChoiceIndex(u8 a)
{
    gTitleInitialEffectsSkipped.f1 = a;
}
