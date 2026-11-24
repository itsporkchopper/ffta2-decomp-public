#include "types.h"

extern void OSi_IrqCallback(u32);

void OSi_IrqTimer1(void)
{
    OSi_IrqCallback(5);
}
