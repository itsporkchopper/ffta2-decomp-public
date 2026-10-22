#include "types.h"

void func_ov013_02136670(void)
{
    u16 *p = (u16 *)0x27fff96;
    if (*p & 1) {
        *p = *p & ~1;
    }
}
