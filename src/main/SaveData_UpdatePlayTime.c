#include "types.h"
extern s32 OS_IsTickAvailable(void);
extern u64 OS_GetTick(void);
extern u64 _ll_udiv(u64 a, u64 b);
extern void SaveData_IncrementPlayTimeSecond(void);
extern struct { u32 a; u32 b; u64 c; u64 d; } gSaveDataPlayTimeClockStorage;
void SaveData_UpdatePlayTime(void)
{
    u64 now;
    s32 n;
    if (OS_IsTickAvailable() == 0 || gSaveDataPlayTimeClockStorage.b == 0) return;
    if (gSaveDataPlayTimeClockStorage.a != 0) {
        gSaveDataPlayTimeClockStorage.c = OS_GetTick();
        return;
    }
    now = OS_GetTick();
    if (now > gSaveDataPlayTimeClockStorage.c) {
        gSaveDataPlayTimeClockStorage.d += now - gSaveDataPlayTimeClockStorage.c;
        n = (s32)_ll_udiv(gSaveDataPlayTimeClockStorage.d << 6, 0x1ff6210);
        if (n > 0) {
            gSaveDataPlayTimeClockStorage.d -= ((u64)((s64)n * 0x1ff6210)) >> 6;
            goto cond;
        body:
            SaveData_IncrementPlayTimeSecond();
            n--;
        cond:
            if (n > 0) goto body;
        }
    }
    gSaveDataPlayTimeClockStorage.c = now;
}
