#include "types.h"

typedef struct { u32 f0; void *e[128]; } TT;
extern TT *data_02128f34;
extern void EfxSequenceResource_ClearCommands(void *);
extern void Mem_FreeAny(void *);

void EfxSequenceResource_Release(s32 i)
{
    void *p = data_02128f34->e[i];
    if (p == 0) return;
    EfxSequenceResource_ClearCommands(p);
    Mem_FreeAny(p);
    data_02128f34->e[i] = 0;
    data_02128f34->f0--;
}
