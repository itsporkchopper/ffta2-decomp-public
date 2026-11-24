#include "types.h"
extern u8 data_02131d04[];
extern void TransferQueue_Push(u32 a, u32 b, void *c, u32 d);
void func_02102d24(void)
{
    TransferQueue_Push(0x22, 0, data_02131d04, 0x400);
}
