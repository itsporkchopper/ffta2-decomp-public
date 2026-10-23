#include "types.h"
extern struct { u32 pad[4]; u16 *p; } data_0212eff8;
extern u16 *func_020a48ec(u32 a, u32 b);
void func_02099e50(u32 a, u32 b)
{
    u16 *r;
    if (data_0212eff8.p != 0) return;
    r = func_020a48ec(a, 0);
    data_0212eff8.p = r;
    if (r != 0 && b != 0) r[6] |= 0x8000;
}
