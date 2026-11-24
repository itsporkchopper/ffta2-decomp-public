#include "types.h"
extern u32 gOsLockedVramBanks;
extern u16 gOsVramBankLockIds[];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern s32 OsCountZeroBits(u32);
void OSi_UnlockVram(u32 mask, u32 val) {
    u32 m;
    u32 irq;
    s32 n;
    irq = OS_DisableInterrupts();
    m = mask & gOsLockedVramBanks & 0x1ff;
w:
    n = 31 - OsCountZeroBits(m);
    if (n >= 0) {
        u32 bit = ~(1 << n);
        m &= bit;
        if (val == gOsVramBankLockIds[n]) {
            gOsVramBankLockIds[n] = 0;
            gOsLockedVramBanks &= bit;
        }
        goto w;
    }
    OS_RestoreInterrupts(irq);
}
