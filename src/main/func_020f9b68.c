#include "types.h"
extern u8 data_02131bd4[];
extern void func_02009594(void *, u32, u32);
void func_020f9b68(u32 *a)
{
    func_02009594(data_02131bd4, 0, 0x18);
    ((u32 *)data_02131bd4)[2] = a[1];
    ((u32 *)data_02131bd4)[3] = a[2];
    ((u32 *)data_02131bd4)[4] = a[4];
    ((u32 *)data_02131bd4)[5] = a[5];
}
