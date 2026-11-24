#include "types.h"
typedef struct { u32 a[21]; } B;
typedef struct { u32 f0, f4, f8; void *fc; } N;
void UnitActor_CopyRenderInstance(u8 *o, N *n)
{
    *(B *)n = *(B *)(o + 0x1c);
    n->fc = n;
    n->f8 = 0;
    n->f0 = 0;
    n->f4 = 0;
}
