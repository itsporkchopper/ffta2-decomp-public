#include "types.h"
extern u8 data_021298b0[];
extern void func_02009650(void *dst, void *src, s32 n);
void func_02047808(void *src, s32 i)
{
    func_02009650(data_021298b0 + i * 16, src, 8);
}
