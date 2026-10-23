#include "types.h"
extern u8 *func_020cb288(void);
extern void *func_020f21b8(u32 i);
extern void func_02009594(void *p, u32 v, u32 n);
void func_020f21e0(u32 i)
{
    u8 *q = func_020cb288();
    void *p = func_020f21b8(i);
    if (*q == 3) func_02009594(p, 0, 4);
}
