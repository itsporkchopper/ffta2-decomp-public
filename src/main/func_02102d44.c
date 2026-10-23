#include "types.h"
extern u8 data_02131d04[];
extern void func_02007b7c(void *p, u32 n);
extern void func_020054d8(void *p, u32 v, u32 n);
void func_02102d44(void)
{
    func_02007b7c(data_02131d04, 0x400);
    func_020054d8(data_02131d04, 0, 0x400);
}
