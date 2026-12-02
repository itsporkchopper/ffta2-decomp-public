#include "types.h"
#include "unit_actor.h"

extern void Mem_Free(u32 ptr);

void UnitActor_ReleasePaletteBuffer(UnitActor *actor)
{
    if (actor->paletteBuffer != 0) {
        Mem_Free(actor->paletteBuffer);
        actor->paletteBuffer = 0;
    }
    actor->unk_ee = 0;
}
