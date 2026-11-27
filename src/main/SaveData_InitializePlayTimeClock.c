#include "types.h"
extern s32 OS_IsTickAvailable(void);
extern u64 OS_GetTick(void);
extern struct { u32 a; u32 b; u64 c; } data_02132e84;
void SaveData_InitializePlayTimeClock(void)
{
    if (OS_IsTickAvailable() == 0) return;
    data_02132e84.b = 1;
    data_02132e84.c = OS_GetTick();
    data_02132e84.a = 1;
}
