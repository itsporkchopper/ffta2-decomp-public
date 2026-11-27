#include "types.h"
extern void CpuSet(void *, void *, u32);
extern u16 OS_GetLockID(void);
extern u8 gCtrdgPrivateWork[];
extern struct { u8 pad[6]; u16 f6; } gCtrdgAccessEnabled;
void CTRDGi_InitCommon(void) {
    u32 z = 0;
    CpuSet(&z, gCtrdgPrivateWork, 0x5000001);
    gCtrdgAccessEnabled.f6 = OS_GetLockID();
}
