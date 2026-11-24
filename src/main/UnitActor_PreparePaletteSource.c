#include "types.h"
#pragma opt_propagation off
extern s32 UnitActor_PreparePaletteBuffer(void *, void *);
extern s32 UnitActor_GetSourcePalette(void *, void *, void *);

BOOL UnitActor_PreparePaletteSource(void *a, void *b)
{
    u32 v;
    BOOL fl;
    if (UnitActor_PreparePaletteBuffer(a, b) == 0) {
        return 0;
    }
    fl = UnitActor_GetSourcePalette(a, b, &v) == 0 ? 0 : (fl = 0, 1);
    return fl;
}
