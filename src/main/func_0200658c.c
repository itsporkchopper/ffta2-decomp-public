#include "types.h"

extern void OSi_IrqCallback(u32);

void func_0200658c(void)
{
    OSi_IrqCallback(3);
}
