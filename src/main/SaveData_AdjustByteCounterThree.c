#include "types.h"
extern u8 *func_020bd270(void);
extern s32 SaveData_AdjustBoundedByteCounter(u8 *p, s32 d);
s32 SaveData_AdjustByteCounterThree(s32 d)
{
    return SaveData_AdjustBoundedByteCounter(func_020bd270() + 0xe7 + 0x2500, d);
}
