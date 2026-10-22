#include "types.h"

extern u8 data_02128030[];
extern void func_02009594(void *, u32, u32);

void func_020262dc(void)
{
    func_02009594(data_02128030, 0, 0x20);
}
