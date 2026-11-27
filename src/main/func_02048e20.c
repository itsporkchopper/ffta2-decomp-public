#include "types.h"
extern void *SystemData_GetClampedTable20Record(u32 a);
extern void BitArray_Test(void *p, u32 n);
void func_02048e20(u32 a)
{
    BitArray_Test(SystemData_GetClampedTable20Record(0xcc), a * 2);
}
