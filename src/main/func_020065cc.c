#include "types.h"

extern void OSi_IrqCallback(u32);

void func_020065cc(void)
{
    OSi_IrqCallback(7);
}
