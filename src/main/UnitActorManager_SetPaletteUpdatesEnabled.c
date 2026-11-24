#include "types.h"

extern void UnitActor_SetPaletteUpdatesEnabled(void *n, u32 x);

typedef struct N {
    struct N *next;
} N;

void UnitActorManager_SetPaletteUpdatesEnabled(u8 *o, u32 x)
{
    N *n = *(N **)(o + 0x25a0);
    goto cond;
body:
    UnitActor_SetPaletteUpdatesEnabled(n, x);
    n = n->next;
cond:
    if (n != 0) goto body;
}
