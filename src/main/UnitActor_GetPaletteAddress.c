#include "types.h"

extern s32 func_0203edf0(void *a);

typedef struct {
    u8 pad[0x10];
    void *f10;
} Q;

typedef struct {
    u8 pad[0x74];
    Q *f74;
} O;

s32 UnitActor_GetPaletteAddress(O *o)
{
    if (o->f74 == 0) return -1;
    return func_0203edf0(o->f74->f10);
}
