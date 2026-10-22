#include "types.h"

extern void func_0201e25c(u32 a);
extern void func_0200353c(void);

void func_0201d968(void)
{
    func_0201e25c(1);
    func_0200353c();
    *(vu32 *)0x04001000 |= 0x10000;
}
