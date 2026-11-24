#include "types.h"

extern void func_0201e25c(u32 a);
extern void GX_DispOn(void);

void Graphics_EnableDisplays(void)
{
    func_0201e25c(1);
    GX_DispOn();
    *(vu32 *)0x04001000 |= 0x10000;
}
