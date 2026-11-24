#include "types.h"

extern void UnitActor_SetPaletteUpdatesEnabled(void *n, u32 x);
extern u32 UnitActor_GetSourcePalette(void *o, void *n, u32 *out);
extern void UnitActor_RebuildPaletteBuffer(void *o, void *n);
extern void UnitActor_BindPaletteOverrideThunk(void *n);

typedef struct N {
    struct N *next;
    u8 pad[0xe8 - 4];
    u32 e8;
} N;

void UnitActorManager_SetPaletteUpdatesWithRefresh(u8 *o, u32 x)
{
    u32 tmp;
    u32 *p;
    N *n;
    n = *(N **)(o + 0x25a0);
    p = &tmp;
    goto cond;
body:
    UnitActor_SetPaletteUpdatesEnabled(n, x);
    if (x != 0) {
        if (UnitActor_GetSourcePalette(o, n, p) != 0) {
            n->e8 = tmp;
        }
        UnitActor_RebuildPaletteBuffer(o, n);
        UnitActor_BindPaletteOverrideThunk(n);
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
