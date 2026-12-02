#include "ability_data.h"
extern s32 BitArray_Test(void *p, u32 n);
s32 SystemData_TestTable20Record204EvenBit(u32 a)
{
    return BitArray_Test(SystemData_GetClampedTable20Record(0xcc), a * 2);
}
