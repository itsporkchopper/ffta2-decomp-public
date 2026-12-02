#include "types.h"

extern void UnitActor_BindPaletteOverride(void *actor);

void UnitActor_BindPaletteOverrideThunk(void *actor)
{
    UnitActor_BindPaletteOverride(actor);
}
