#include "types.h"

extern void *func_020de0cc(void);
extern void func_020de188(void *p, s32 a);

void func_020e02b8(void)
{
    void *p = func_020de0cc();

    if (p == 0) return;
    func_020de188(p, 0);
}
