#include "types.h"

extern void UnitActor_BindPaletteOverride(void *o);

void UnitActor_BindPaletteOverrideThunk(void *o)
{
    UnitActor_BindPaletteOverride(o);
}
