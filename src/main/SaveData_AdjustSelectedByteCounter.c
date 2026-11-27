#include "types.h"
extern u8 *SaveData_GetUnitRosterBase(void);
extern void SaveData_AdjustByteCounterZero(u32);
extern void SaveData_AdjustByteCounterOne(u32);
extern void SaveData_AdjustByteCounterTwo(u32);
extern void SaveData_AdjustByteCounterThree(u32);
s32 SaveData_AdjustSelectedByteCounter(u32 a, u32 b)
{
    u32 old;
    u32 n;
    switch (a) {
    case 0:
        old = SaveData_GetUnitRosterBase()[0x25e4];
        SaveData_AdjustByteCounterZero(b);
        n = SaveData_GetUnitRosterBase()[0x25e4];
        break;
    case 1:
        old = SaveData_GetUnitRosterBase()[0x25e5];
        SaveData_AdjustByteCounterOne(b);
        n = SaveData_GetUnitRosterBase()[0x25e5];
        break;
    case 2:
        old = SaveData_GetUnitRosterBase()[0x25e6];
        SaveData_AdjustByteCounterTwo(b);
        n = SaveData_GetUnitRosterBase()[0x25e6];
        break;
    case 3:
        old = SaveData_GetUnitRosterBase()[0x25e7];
        SaveData_AdjustByteCounterThree(b);
        n = SaveData_GetUnitRosterBase()[0x25e7];
        break;
    default:
        return 0;
    }
    return old != n;
}
