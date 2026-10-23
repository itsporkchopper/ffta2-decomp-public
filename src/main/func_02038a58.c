#include "types.h"

typedef struct { u32 f0; void *e[128]; } TT;
extern TT *data_02128f34;
extern void func_020393a8(void *);
extern void func_02030454(void *);

void func_02038a58(s32 i)
{
    void *p = data_02128f34->e[i];
    if (p == 0) return;
    func_020393a8(p);
    func_02030454(p);
    data_02128f34->e[i] = 0;
    data_02128f34->f0--;
}
