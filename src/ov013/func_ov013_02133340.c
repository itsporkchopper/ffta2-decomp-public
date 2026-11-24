#include "types.h"

typedef struct { u8 p0[2]; u16 f2; u16 f4; s16 f6; u8 p8[2]; u16 fa; } G;
extern G gWirelessSession;

extern void func_ov013_0213300c(s32 a);
extern u32 func_ov013_02135658(void);
extern void Wireless_SetPhase(s32 a);
extern void WirelessManager_Finalize(void);

s32 func_ov013_02133340(s32 a)
{
    u32 r;
    s32 i;
    if (gWirelessSession.f6 < a) gWirelessSession.f6++;
    func_ov013_0213300c(1);
    r = func_ov013_02135658();
    i = 1;
    goto cond;
body:
    if (r & (1 << i)) {
        Wireless_SetPhase(5);
        return 0;
    }
    i++;
cond:
    if (i < 2) goto body;
    if (gWirelessSession.f6 < a) return 0;
    WirelessManager_Finalize();
    Wireless_SetPhase(0);
    return 1;
}
