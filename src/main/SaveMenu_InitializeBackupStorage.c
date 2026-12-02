#include "types.h"

typedef struct {
    u16 backupLockId;
    u16 pad;
    u8 directoryBlocks[0x1b8];
} S;

extern s32 Language_InitializeResourceIndexFromOwnerInfo(void);
extern void SaveMenu_SetRememberedSlotIndex(s32 slotIndex);
extern void SaveMenu_ClearBackupInitializationStoragePrefix(void);
extern s32 SaveMenu_ProbeBackupCapacity(void *backupLockIdOut);
extern s32 SaveMenu_ReadDirectoryBlocks(s32 task, void *directoryBlocksOut, void *backupLockIdAddress);
extern s32 SaveMenu_HasInvalidDirectoryMarkers(void *directoryBlocks);
extern void SaveMenu_InitializeEmptyDirectoryBlocks(void *directoryBlocks);
extern s32 SaveMenu_WriteBackupBlocking(s32 task, void *backupLockIdAddress, void *buf, s32 n, s32 backupOffset);
extern s32 SaveMenu_LoadOrInitializeLanguageRecord(void *backupLockIdAddress, s32 n);
extern void OS_ReleaseLockID(u32 h);

s32 SaveMenu_InitializeBackupStorage(void)
{
    S s;
    s32 result;
    s32 backupCapacity;
    s32 r6 = 0;
    Language_InitializeResourceIndexFromOwnerInfo();
    SaveMenu_SetRememberedSlotIndex(-1);
    SaveMenu_ClearBackupInitializationStoragePrefix();
    backupCapacity = SaveMenu_ProbeBackupCapacity(&s.backupLockId);
    if (backupCapacity < 0) return 1;
    result = SaveMenu_ReadDirectoryBlocks(r6, s.directoryBlocks, &s.backupLockId);
    if (result == 0) {
        if (SaveMenu_HasInvalidDirectoryMarkers(s.directoryBlocks) == 1) {
            SaveMenu_InitializeEmptyDirectoryBlocks(s.directoryBlocks);
            result = SaveMenu_WriteBackupBlocking(r6, &s.backupLockId, s.directoryBlocks, 0x1b8, r6);
            r6 = 1;
        }
        if (result == 0) result = SaveMenu_LoadOrInitializeLanguageRecord(&s.backupLockId, backupCapacity);
    }
    OS_ReleaseLockID(s.backupLockId);
    s.backupLockId = 0;
    if (result != 1) return 0;
    if (r6 == 1) return 0x400;
    return 1;
}
