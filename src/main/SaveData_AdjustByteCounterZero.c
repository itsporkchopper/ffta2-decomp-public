#include "types.h"
extern u8 *func_020bd270(void);
extern s32 SaveData_AdjustBoundedByteCounter(u8 *p, s32 d);
s32 SaveData_AdjustByteCounterZero(s32 d)
{
    return SaveData_AdjustBoundedByteCounter(func_020bd270() + 0x1e4 + 0x2400, d);
}
