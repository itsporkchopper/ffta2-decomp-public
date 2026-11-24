#include "types.h"
extern BOOL CARD_TryWaitBackupAsync(void);
extern void CARD_WaitBackupAsync(void);
extern void CARDi_UnlockResource(u32, u32);
void CARD_UnlockBackup(u32 a) {
    if (CARD_TryWaitBackupAsync() == 0) {
        CARD_WaitBackupAsync();
    }
    CARDi_UnlockResource(a, 2);
}
