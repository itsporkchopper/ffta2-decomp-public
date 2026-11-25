#include "types.h"

typedef struct { u8 p0[0x10]; s32 f10; u8 p14[8]; s32 f1c; } G;
extern G gWirelessSession;
extern s32 gWirelessLastSysState;
extern s32 data_ov013_02138204;
extern s32 gWirelessFoundParentCount;
extern s32 data_ov013_0213d168;

extern s32 WH_GetSystemState(void);
extern void Wireless_StepDataSharing(void);

void func_ov013_02133fa0(void)
{
    s32 r = WH_GetSystemState();
    gWirelessLastSysState = r;
    if (r == 3 || (r == 2 && gWirelessFoundParentCount == 0)) {
        data_ov013_0213d168 = 1;
    } else {
        data_ov013_0213d168 = 0;
    }
    Wireless_StepDataSharing();
    if (data_ov013_02138204 == gWirelessSession.f1c) {
        gWirelessSession.f10++;
    }
}
