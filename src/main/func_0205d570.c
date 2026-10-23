#include "types.h"
extern void *func_0205d4f8(void);
extern u32 func_0205d820(void *a);
u32 func_0205d570(void)
{
    void *p = func_0205d4f8();
    if (p == 0) return 0;
    return func_0205d820(p);
}
