#include "types.h"
extern void UnitActor_UpdateInstanceTileVertexColorMode(void);
typedef struct { u8 p[0x2c]; u32 f2c; u8 q[6]; s16 f36; s16 f38; s16 f3a; u8 r[0x2c]; void *f68; void *f6c; } A;
void UnitActor_SetTileVertexColorUpdatesEnabled(A *a, s32 f)
{
    if (f != 0) {
        a->f68 = (void *)UnitActor_UpdateInstanceTileVertexColorMode;
        a->f6c = a;
    } else {
        a->f68 = 0;
        a->f2c &= ~0x2000000;
    }
    a->f36 = -1;
    a->f38 = -1;
    a->f3a = -1;
}
