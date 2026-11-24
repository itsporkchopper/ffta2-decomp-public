#include "types.h"

extern void OSi_IrqCallback(u32);

void func_0200657c(void)
{
    OSi_IrqCallback(2);
}
