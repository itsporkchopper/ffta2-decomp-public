#include "types.h"
extern void SaveData_ClearBlocks(void);
extern void SaveData_ClearMenuOptionFlags(void);
extern void SaveData_AdjustByteCounterZero(u32);
extern void SaveData_AdjustByteCounterOne(u32);
extern void SaveData_AdjustByteCounterTwo(u32);
extern void SaveData_AdjustByteCounterThree(u32);
void SaveData_ResetBlocksAndInitializeCounters(void)
{
    SaveData_ClearBlocks();
    SaveData_ClearMenuOptionFlags();
    SaveData_AdjustByteCounterZero(1);
    SaveData_AdjustByteCounterOne(1);
    SaveData_AdjustByteCounterTwo(1);
    SaveData_AdjustByteCounterThree(1);
}
