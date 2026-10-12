#include "types.h"

extern u8 *func_020e89a0(void);

void func_ov004_02139824(int a, u8 b)
{
    u8 *p = func_020e89a0();
    p += a;
    p[0x14] = b;
}
