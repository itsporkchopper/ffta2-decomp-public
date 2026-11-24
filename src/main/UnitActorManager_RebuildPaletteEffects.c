#include "types.h"

extern void UnitActor_RefreshPaletteEffectMode(void *n);
extern void UnitActor_RebuildPaletteBuffer(void *self, void *n);

typedef struct N { struct N *next; } N;

void UnitActorManager_RebuildPaletteEffects(u8 *self)
{
    N *n;
    n = *(N **)(self + 0x25a0);
    goto cond;
body:
    UnitActor_RefreshPaletteEffectMode(n);
    UnitActor_RebuildPaletteBuffer(self, n);
    n = n->next;
cond:
    if (n != 0) goto body;
}
