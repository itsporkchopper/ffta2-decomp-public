#include "types.h"

typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; u16 f8; } T;

extern u8 *WirelessDriver_GetWork(void);
extern s32 WirelessDriver_CheckAllowedStates(s32 a, s32 b);
extern void WirelessDriver_SetCommandCallback(s32 a, s32 b);
extern s32 func_ov013_0213614c(T *t, s32 n);

s32 func_ov013_02138138(s32 a, u16 b, u16 c, u16 d, u16 e)
{
    T t;
    s32 r;

    WirelessDriver_GetWork();
    r = WirelessDriver_CheckAllowedStates(1, 2);
    if (r != 0) {
        return r;
    }
    WirelessDriver_SetCommandCallback(0x1e, a);
    t.f0 = 0x1e;
    t.f2 = b;
    t.f4 = c;
    t.f6 = d;
    t.f8 = e;
    r = func_ov013_0213614c(&t, 10);
    if (r == 0) {
        r = 2;
    }
    return r;
}
