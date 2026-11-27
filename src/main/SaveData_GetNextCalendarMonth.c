#include "types.h"
u8 SaveData_GetNextCalendarMonth(u32 a)
{
    if (a != 12) return a + 1;
    return 1;
}
