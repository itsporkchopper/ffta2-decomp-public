#include "types.h"
extern struct { u32 pad[4]; void *p; } data_0212eff8;
extern void func_020a49c0(void *p);
void func_02099e94(void)
{
    if (data_0212eff8.p == 0) return;
    func_020a49c0(data_0212eff8.p);
    data_0212eff8.p = 0;
}
