#include "types.h"

extern BOOL UnitActor_ArePaletteUpdatesEnabled(void *n);
extern u32 UnitActor_PreparePaletteBuffer(void *manager, void *n);

u32 UnitActor_PollPaletteReady(void *actorManager, void *actor)
{
    if (UnitActor_ArePaletteUpdatesEnabled(actor) == 0) return 1;
    if (UnitActor_PreparePaletteBuffer(actorManager, actor) == 0) return 0;
    return 1;
}
