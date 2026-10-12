#include "types.h"

extern u8 *data_ov005_02138dc0;
extern void func_020e8a70(u32);

void func_ov005_021335f8(void)
{
    func_020e8a70(*(u32 *)(data_ov005_02138dc0 + 0x3e8));
}
