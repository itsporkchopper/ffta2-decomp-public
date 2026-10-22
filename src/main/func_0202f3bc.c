#include "types.h"

typedef struct G { void *buf; } G;
extern G *data_02128b84;
extern void *func_02030214(s32 a, s32 b);
extern void func_02009594(void *p, s32 v, s32 n);

void func_0202f3bc(void)
{
    G *g;
    void *r = func_02030214(0x200, 0);
    g = data_02128b84;
    g->buf = r;
    func_02009594(data_02128b84->buf, 0, 0x200);
}
