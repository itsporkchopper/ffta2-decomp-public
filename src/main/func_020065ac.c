#include "types.h"

extern void OSi_IrqCallback(u32);

void func_020065ac(void)
{
    OSi_IrqCallback(5);
}
