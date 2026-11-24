#include "types.h"

extern u32 data_ov008_02139b54[];
extern u8 data_ov008_02139c90[];
extern void SubBgChar_QueueTransfer(u32 a, u8 *b, u32 c, u32 d, u32 e);

void func_ov008_02137748(u32 i)
{
    SubBgChar_QueueTransfer(1, data_ov008_02139c90, data_ov008_02139b54[i], 0x80, 0);
}
