#include "types.h"

typedef struct { u32 f0; void *e[128]; } TT;
extern TT *data_02128f34;
extern void EfxCommandResource_Release(void *, s32);

void EfxSequenceResource_ReleaseCommand(s32 i, s32 b)
{
    if (data_02128f34->e[i] == 0) return;
    EfxCommandResource_Release(data_02128f34->e[i], b);
}
