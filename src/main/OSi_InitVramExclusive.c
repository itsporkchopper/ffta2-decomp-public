#include "types.h"
extern u32 gOsLockedVramBanks;
extern u16 gOsVramBankLockIds[];
void OSi_InitVramExclusive(void) {
    s32 i;
    gOsLockedVramBanks = 0;
    for (i = 0; i < 9; i++) {
        gOsVramBankLockIds[i] = 0;
    }
}
