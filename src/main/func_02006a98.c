#include "types.h"

void func_02006a98(void)
{
    vu16 *p = (vu16 *)0x4000204;
    *p = *p & ~0x80;
}
