#include "types.h"
typedef struct { u8 p[0xda]; u16 fda; } A;
void UnitActor_SetHideMark(A *a, s32 f)
{
    if (f) a->fda |= 0x4000; else a->fda &= ~0x4000;
}
