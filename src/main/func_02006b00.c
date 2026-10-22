#include "types.h"

void func_02006b00(void)
{
    vu16 *p = (vu16 *)0x4000204;
    *p = *p & ~0x800;
}
