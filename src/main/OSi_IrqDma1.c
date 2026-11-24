#include "types.h"

extern void OSi_IrqCallback(u32);

void OSi_IrqDma1(void)
{
    OSi_IrqCallback(1);
}
