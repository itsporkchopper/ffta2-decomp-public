#include "types.h"
extern void CpuSet(void *, void *, u32);
extern u16 OS_GetLockID(void);
extern u8 data_0212138c[];
extern struct { u8 pad[6]; u16 f6; } gCtrdgAccessEnabled;
void CTRDGi_InitCommon(void) {
    u32 z = 0;
    CpuSet(&z, data_0212138c, 0x5000001);
    gCtrdgAccessEnabled.f6 = OS_GetLockID();
}
