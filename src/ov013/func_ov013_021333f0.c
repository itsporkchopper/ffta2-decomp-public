#include "types.h"

typedef struct { u8 p0[6]; s16 f6; } G;
extern G gWirelessSession;
extern s32 data_ov013_0213d168;
extern s32 data_ov013_0213d16c;
extern u8 data_ov013_0213c24c[];

extern s32 WH_GetSystemState(void);
extern void func_ov013_021350f8(void);
extern void WirelessManager_Finalize(void);
extern void Wireless_SetPhase(s32 a);
extern void func_ov013_02135bac(s32 a, void *b);

#pragma opt_propagation off
s32 func_ov013_021333f0(s32 a)
{
    if (gWirelessSession.f6 < a) {
        s32 t = data_ov013_0213d168;
        gWirelessSession.f6++;
        if (t != 0) return 0;
    }
    if (data_ov013_0213d168 != 0) {
        if (WH_GetSystemState() == 2) func_ov013_021350f8();
fin:
        WirelessManager_Finalize();
        Wireless_SetPhase(0);
        return 0;
    }
    if (WH_GetSystemState() == 2) {
        func_ov013_021350f8();
        return 1;
    }
    if (WH_GetSystemState() == 1) {
        s32 i = data_ov013_0213d16c;
        if (i < 0) goto fin;
        func_ov013_02135bac(5, data_ov013_0213c24c + i * 0xc0);
        Wireless_SetPhase(2);
        return 1;
    }
    return 0;
}
