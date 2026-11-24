#include "types.h"

extern u32 data_021326e8[];
extern u8 data_02132cd0[];
extern void SubBgChar_QueueTransfer(u32 a, void *b, u32 c, u32 d, u32 e);

void func_0210de1c(u32 idx, u32 a)
{
    SubBgChar_QueueTransfer(a, data_02132cd0, data_021326e8[idx], 0x80, 0);
}
