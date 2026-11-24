#include "types.h"

extern BOOL UnitActor_ArePaletteUpdatesEnabled(void *n);
extern u32 UnitActor_PreparePaletteBuffer(void *s, void *n);

u32 UnitActor_PollPaletteReady(void *manager, void *actor)
{
    if (UnitActor_ArePaletteUpdatesEnabled(actor) == 0) return 1;
    if (UnitActor_PreparePaletteBuffer(manager, actor) == 0) return 0;
    return 1;
}
