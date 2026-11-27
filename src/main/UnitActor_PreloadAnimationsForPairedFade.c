#include "types.h"

extern void UnitActor_PreloadAnimation(void *, void *, s32, s32);

void UnitActor_PreloadAnimationsForPairedFade(void *a, void *b)
{
    UnitActor_PreloadAnimation(a, b, 3, 0);
    UnitActor_PreloadAnimation(a, b, 2, 0);
}
