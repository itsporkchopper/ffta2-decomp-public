#include "types.h"

extern u16 OS_GetLockID(void);
extern void CARD_LockBackup(u32 a);
extern void CARD_UnlockBackup(u32 a);
extern u32 CARD_IdentifyBackup(u32 backupType);
extern void CARD_GetResultCode(void);
extern u32 CARD_GetCurrentBackupType(void);
extern s32 CARD_GetBackupTotalSize(void);

static inline BOOL chk(void)
{
    return (CARD_GetCurrentBackupType() & 0xff) == 1;
}

s32 SaveMenu_ProbeBackupCapacity(u16 *backupLockIdOut)
{
    u32 identifyResult;
    *backupLockIdOut = OS_GetLockID();
    CARD_LockBackup(*backupLockIdOut);
    identifyResult = CARD_IdentifyBackup(0x1001);
    if (identifyResult == 0) CARD_GetResultCode();
    CARD_UnlockBackup(*backupLockIdOut);
    if (identifyResult == 0) return -1;
    if (!chk()) return -1;
    if (CARD_GetCurrentBackupType() != 0x1001) return 0x1000 - 0x1001 + 0;
    return CARD_GetBackupTotalSize() - 0x40;
}
