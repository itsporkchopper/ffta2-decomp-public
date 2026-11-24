#include "types.h"

extern void OSi_IrqCallback(u32);

void OSi_IrqTimer3(void)
{
    OSi_IrqCallback(7);
}
