#include "types.h"

typedef struct {
    volatile u16 moduleInfoAcknowledged;
    u16 lockId;
} CtrdgPrivateWork;

typedef struct {
    u32 accessEnabled;
    CtrdgPrivateWork work;
} CtrdgCommonStorage;

// linker-alias: gCtrdgPrivateWork gCtrdgAccessEnabled 4 .bss
CtrdgCommonStorage gCtrdgAccessEnabled;
extern CtrdgPrivateWork gCtrdgPrivateWork;

extern void CpuSet(void *, void *, u32);
extern u16 OS_GetLockID(void);
void CTRDGi_InitCommon(void) {
    u32 z = 0;
    CpuSet(&z, &gCtrdgPrivateWork, 0x5000001);
    gCtrdgAccessEnabled.work.lockId = OS_GetLockID();
}
