#include "types.h"

extern void *func_02030214(s32 a, s32 b);
extern void func_02009594(void *p, s32 a, s32 b);
extern void **data_02128b74;

void func_0202bbbc(void)
{
    data_02128b74[0] = func_02030214(0x200, 0);
    func_02009594(data_02128b74[0], 0, 0x200);
}
