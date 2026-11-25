#include "types.h"

typedef struct { u8 p[0x10]; s32 f10; } G;
extern G gWirelessSession;
extern u8 gWirelessResult;

extern s32 WirelessManager_GetLastError(void);
extern void WirelessManager_Finalize(void);
extern void Wireless_SetPhase(s32 a);

s32 Wireless_HandleError(void)
{
    s32 r = 0;
    if (gWirelessSession.f10 == 0) {
        if (WirelessManager_GetLastError() == 0xc) {
            gWirelessResult = 4;
            r = 1;
        }
        if (WirelessManager_GetLastError() == 0x14) {
            gWirelessResult = 5;
            r = 1;
        }
        WirelessManager_GetLastError();
        WirelessManager_GetLastError();
    }
    WirelessManager_Finalize();
    Wireless_SetPhase(0);
    return r;
}
