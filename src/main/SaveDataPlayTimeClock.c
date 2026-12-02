#include "types.h"

typedef struct {
    u32 paused;
    u32 initialized;
    u64 previousTick;
    u64 uncreditedTicks;
} SaveDataPlayTimeClock;

SaveDataPlayTimeClock gSaveDataPlayTimeClockStorage;

extern s32 OS_IsTickAvailable(void);
extern u64 OS_GetTick(void);
void SaveData_InitializePlayTimeClock(void)
{
    if (OS_IsTickAvailable() == 0) return;
    gSaveDataPlayTimeClockStorage.initialized = 1;
    gSaveDataPlayTimeClockStorage.previousTick = OS_GetTick();
    gSaveDataPlayTimeClockStorage.paused = 1;
}

extern u64 _ll_udiv(u64 a, u64 b);
extern void SaveData_IncrementPlayTimeSecond(void);
void SaveData_UpdatePlayTime(void)
{
    u64 now;
    s32 n;
    if (OS_IsTickAvailable() == 0 || gSaveDataPlayTimeClockStorage.initialized == 0) return;
    if (gSaveDataPlayTimeClockStorage.paused != 0) {
        gSaveDataPlayTimeClockStorage.previousTick = OS_GetTick();
        return;
    }
    now = OS_GetTick();
    if (now > gSaveDataPlayTimeClockStorage.previousTick) {
        gSaveDataPlayTimeClockStorage.uncreditedTicks += now - gSaveDataPlayTimeClockStorage.previousTick;
        n = (s32)_ll_udiv(gSaveDataPlayTimeClockStorage.uncreditedTicks << 6, 0x1ff6210);
        if (n > 0) {
            gSaveDataPlayTimeClockStorage.uncreditedTicks -= ((u64)((s64)n * 0x1ff6210)) >> 6;
            goto cond;
        body:
            SaveData_IncrementPlayTimeSecond();
            n--;
        cond:
            if (n > 0) goto body;
        }
    }
    gSaveDataPlayTimeClockStorage.previousTick = now;
}

void SaveData_PausePlayTime(void)
{
    gSaveDataPlayTimeClockStorage.paused = 1;
}

void SaveData_ResumePlayTime(void)
{
    gSaveDataPlayTimeClockStorage.paused = 0;
}
