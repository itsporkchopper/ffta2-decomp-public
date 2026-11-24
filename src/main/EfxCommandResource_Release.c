#include "types.h"

typedef struct { u8 pad[0x2c]; void *p[16]; } O;
extern void EfxCommandResource_ClearEntries(void *);
extern void Mem_FreeAny(void *);

void EfxCommandResource_Release(O *o, s32 i)
{
    if (i >= 0x10) return;
    if (o->p[i] == 0) return;
    EfxCommandResource_ClearEntries(o->p[i]);
    Mem_FreeAny(o->p[i]);
    o->p[i] = 0;
}
