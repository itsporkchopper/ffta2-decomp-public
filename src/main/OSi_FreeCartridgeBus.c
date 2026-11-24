#include "types.h"

void OSi_FreeCartridgeBus(void)
{
    vu16 *p = (vu16 *)0x4000204;
    *p = *p | 0x80;
}
