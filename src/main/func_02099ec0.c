#include "types.h"
extern struct { u32 pad[4]; void *p; } data_0212eff8;
extern void func_020a49d4(void *p, u32 a, u32 b, u32 c, u32 d, u32 e);
void func_02099ec0(u32 a, u32 b, u32 c)
{
    if (data_0212eff8.p == 0) return;
    func_020a49d4(data_0212eff8.p, a, b, c, 0, 0);
}
