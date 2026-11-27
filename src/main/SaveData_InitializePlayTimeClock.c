#include "types.h"
extern s32 OS_IsTickAvailable(void);
extern u64 OS_GetTick(void);
extern struct { u32 a; u32 b; u64 c; } gSaveDataPlayTimeClockStorage;
void SaveData_InitializePlayTimeClock(void)
{
    if (OS_IsTickAvailable() == 0) return;
    gSaveDataPlayTimeClockStorage.b = 1;
    gSaveDataPlayTimeClockStorage.c = OS_GetTick();
    gSaveDataPlayTimeClockStorage.a = 1;
}
