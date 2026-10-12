#include "types.h"

extern u8 data_ov004_0213e0c8[];
extern void func_020caa18(void *);

void func_ov004_0213d264(void)
{
    func_020caa18(*(u8 **)(data_ov004_0213e0c8 + 8) + 0x1ac + 0x8c00);
}
