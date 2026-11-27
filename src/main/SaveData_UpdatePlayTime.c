#include "types.h"
extern s32 OS_IsTickAvailable(void);
extern u64 OS_GetTick(void);
extern u64 _ll_udiv(u64 a, u64 b);
extern void SaveData_IncrementPlayTimeSecond(void);
extern struct { u32 a; u32 b; u64 c; u64 d; } data_02132e84;
void SaveData_UpdatePlayTime(void)
{
    u64 now;
    s32 n;
    if (OS_IsTickAvailable() == 0 || data_02132e84.b == 0) return;
    if (data_02132e84.a != 0) {
        data_02132e84.c = OS_GetTick();
        return;
    }
    now = OS_GetTick();
    if (now > data_02132e84.c) {
        data_02132e84.d += now - data_02132e84.c;
        n = (s32)_ll_udiv(data_02132e84.d << 6, 0x1ff6210);
        if (n > 0) {
            data_02132e84.d -= ((u64)((s64)n * 0x1ff6210)) >> 6;
            goto cond;
        body:
            SaveData_IncrementPlayTimeSecond();
            n--;
        cond:
            if (n > 0) goto body;
        }
    }
    data_02132e84.c = now;
}
