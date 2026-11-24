#include "types.h"

extern void OSi_IrqCallback(u32);

void OSi_IrqTimer2(void)
{
    OSi_IrqCallback(6);
}
