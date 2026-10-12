#include "types.h"

extern u8 *func_020e89a0(void);

void func_ov004_02139824(int a, u8 b)
{
    func_020e89a0()[a + 0x14] = b;
}
