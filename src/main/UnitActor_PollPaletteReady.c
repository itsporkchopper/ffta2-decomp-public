#include "types.h"

extern BOOL UnitActor_ArePaletteUpdatesEnabled(void *n);
extern u32 UnitActor_PreparePaletteBuffer(void *s, void *n);

u32 UnitActor_PollPaletteReady(void *s, void *n)
{
    if (UnitActor_ArePaletteUpdatesEnabled(n) == 0) return 1;
    if (UnitActor_PreparePaletteBuffer(s, n) == 0) return 0;
    return 1;
}
