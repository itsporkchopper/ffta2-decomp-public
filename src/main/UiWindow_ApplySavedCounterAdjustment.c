#include "types.h"

extern u8 *SaveData_GetUnitRosterBase(void);
extern void SaveData_AdjustByteCounterZero(s32 v);
extern void SaveData_AdjustByteCounterOne(s32 v);
extern void SaveData_AdjustByteCounterTwo(s32 v);
extern void SaveData_AdjustByteCounterThree(s32 v);

void UiWindow_ApplySavedCounterAdjustment(u8 *self, u32 idx)
{
    u8 a;
    u8 b;
    s32 r;
    u32 v;

    switch (idx) {
    case 0:
        a = self[0xb];
        b = self[0xc];
        v = SaveData_GetUnitRosterBase()[0x25e4];
        break;
    case 1:
        a = self[0xd];
        b = self[0xe];
        v = SaveData_GetUnitRosterBase()[0x25e5];
        break;
    case 2:
        a = self[0xf];
        b = self[0x10];
        v = SaveData_GetUnitRosterBase()[0x25e6];
        break;
    case 3:
        a = self[0x11];
        b = self[0x12];
        v = SaveData_GetUnitRosterBase()[0x25e7];
        break;
    }
    switch (a) {
    case 0:
        r = b - v;
        break;
    case 1:
        r = b;
        break;
    case 2:
        r = -b;
        break;
    }
    switch (idx) {
    case 0:
        SaveData_AdjustByteCounterZero(r);
        break;
    case 1:
        SaveData_AdjustByteCounterOne(r);
        break;
    case 2:
        SaveData_AdjustByteCounterTwo(r);
        break;
    case 3:
        SaveData_AdjustByteCounterThree(r);
        break;
    }
}
