#include "types.h"
extern void UnitActor_RebuildPaletteBuffer();
typedef struct { u8 p[0xd8]; u16 fd8; } N;
void UnitActor_SetPaletteDesaturationEnabled(void *a, N *n, s32 f)
{
    n->fd8 = (f != 0);
    UnitActor_RebuildPaletteBuffer(a, n);
}
