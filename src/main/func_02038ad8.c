#include "types.h"

typedef struct { u32 f0; void *e[128]; } TT;
extern TT *data_02128f34;
extern void func_020394d0(void *, s32);

void func_02038ad8(s32 i, s32 b)
{
    if (data_02128f34->e[i] == 0) return;
    func_020394d0(data_02128f34->e[i], b);
}
