#include "types.h"

extern void OSi_IrqCallback(u32);

void func_0200656c(void)
{
    OSi_IrqCallback(1);
}
