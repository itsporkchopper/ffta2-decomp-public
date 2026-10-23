#include "types.h"
typedef struct { s32 f0; } G;
extern G data_0212f31c;
extern void func_020a18a4(s32 a);
void func_020a4b40(void)
{
    G *g = &data_0212f31c;
    s32 t = g->f0;
    if (t == -1) return;
    func_020a18a4(1);
    data_0212f31c.f0 = -1;
}
