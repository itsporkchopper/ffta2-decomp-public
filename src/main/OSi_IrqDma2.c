#include "types.h"

extern void OSi_IrqCallback(u32);

void OSi_IrqDma2(void)
{
    OSi_IrqCallback(2);
}
