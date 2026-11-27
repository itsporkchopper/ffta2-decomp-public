#include "types.h"
extern void *SystemData_GetClampedTable20Record(u32 a);
extern void BitArray_Test(void *p, u32 n);
void SystemData_TestTable20Record204EvenBit(u32 a)
{
    BitArray_Test(SystemData_GetClampedTable20Record(0xcc), a * 2);
}
