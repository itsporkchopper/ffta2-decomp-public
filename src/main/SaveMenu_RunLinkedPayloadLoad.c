#include "types.h"

extern void SoftReset_SetInhibit(u32 n);
extern void FileEntry_SetBackupActivityMarker(u32 backupActivityMarker);
extern void SaveData_PausePlayTime(void);
extern void SaveData_ResumePlayTime(void);
extern void SoftReset_ClearInhibit(u32 n);
extern void SaveMenu_SetExtraSceneSaveConfirmationFlag(u32 extraSceneSaveConfirmationFlag);
extern u32 SaveMenu_LoadSlotTwoLinkedPayloads(u32 task, void *backupLockIdAddress);
extern void SaveMenu_ReleaseWorkBufferAndBackupLock(void *ioState);

u32 SaveMenu_RunLinkedPayloadLoad(u32 task)
{
    u32 loadResult;
    u32 backupLockId;
    SoftReset_SetInhibit(1);
    FileEntry_SetBackupActivityMarker(1);
    SaveData_PausePlayTime();
    loadResult = SaveMenu_LoadSlotTwoLinkedPayloads(task, &backupLockId);
    SaveMenu_ReleaseWorkBufferAndBackupLock(&backupLockId);
    SaveData_ResumePlayTime();
    FileEntry_SetBackupActivityMarker(0);
    SoftReset_ClearInhibit(1);
    SaveMenu_SetExtraSceneSaveConfirmationFlag(0);
    return loadResult;
}
