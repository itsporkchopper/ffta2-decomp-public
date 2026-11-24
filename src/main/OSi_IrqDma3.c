#include "types.h"

extern void OSi_IrqCallback(u32);

void OSi_IrqDma3(void)
{
    OSi_IrqCallback(3);
}
