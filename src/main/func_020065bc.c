#include "types.h"

extern void OSi_IrqCallback(u32);

void func_020065bc(void)
{
    OSi_IrqCallback(6);
}
