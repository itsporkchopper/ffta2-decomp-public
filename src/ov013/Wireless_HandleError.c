#include "types.h"

typedef struct { u8 p[0x10]; s32 f10; } G;
extern G gWirelessSession;
extern u8 data_ov013_0213d18e;

extern s32 func_ov013_02135678(void);
extern void WirelessManager_Finalize(void);
extern void Wireless_SetPhase(s32 a);

s32 func_ov013_021334c4(void)
{
    s32 r = 0;
    if (gWirelessSession.f10 == 0) {
        if (func_ov013_02135678() == 0xc) {
            data_ov013_0213d18e = 4;
            r = 1;
        }
        if (func_ov013_02135678() == 0x14) {
            data_ov013_0213d18e = 5;
            r = 1;
        }
        func_ov013_02135678();
        func_ov013_02135678();
    }
    WirelessManager_Finalize();
    Wireless_SetPhase(0);
    return r;
}
