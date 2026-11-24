#include "types.h"
extern void UnitActor_RebuildPaletteBuffer();
typedef struct { u8 p[0xd8]; u16 fd8; } N;
void func_02059d5c(void *a, N *n, s32 f)
{
    n->fd8 = (f != 0);
    UnitActor_RebuildPaletteBuffer(a, n);
}
