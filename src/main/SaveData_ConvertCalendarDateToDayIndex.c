#include "types.h"
u8 SaveData_ConvertCalendarDateToDayIndex(u32 a, u32 b)
{
    return (a - 1) * 20 + b;
}
