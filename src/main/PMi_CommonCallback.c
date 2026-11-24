#include "types.h"

typedef struct {
    u8 pad0[4];
    u32 f4;
    u32 f8;
    u8 pad[0x18];
    u32 *f24;
} T;

typedef struct {
    u16 *p;
    u32 pad;
} E;

typedef struct {
    u16 a;
    u8 pad[6];
} F;

extern T gPowerManagementState;
extern E gPowerRegisterOutputBufferView[];
extern F gPowerRegisterResults[];
extern void PMi_CallCallbackAndUnlock(u32);

void PMi_CommonCallback(u32 a, u32 b, u32 c)
{
    u32 t;
    u16 v;
    u8 w;
    if (c != 0) {
        PMi_CallCallbackAndUnlock(2);
        return;
    }
    t = (u16)((b & 0x7f00) >> 8);
    v = (u16)(b & 0xff);
    if (t >= 0x70 && t <= 0x74) {
        t -= 0x70;
        w = v;
        if (gPowerRegisterOutputBufferView[t].p != 0) {
            *gPowerRegisterOutputBufferView[t].p = w;
        }
        gPowerRegisterResults[t].a = 1;
        v = 0;
    } else if (t == 0x60) {
        gPowerManagementState.f4 = 1;
    } else if (t == 0x62) {
        gPowerManagementState.f8 = 1;
    } else if (t == 0x67) {
        if (gPowerManagementState.f24 != 0) {
            *gPowerManagementState.f24 = v;
        }
        v = 0;
    }
    PMi_CallCallbackAndUnlock(v);
}
