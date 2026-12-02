#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;

extern void SoftReset_SetInhibit(s32);
extern void FileEntry_SetBackupActivityMarker(s32);
extern void SaveData_PausePlayTime(void);
extern s32 SaveMenu_WriteSlotTwoSave(T *task, u32 *backupLockIdAddress);
extern void SaveMenu_ReleaseWorkBufferAndBackupLock(u32 *ioState);
extern void SaveData_ResumePlayTime(void);
extern void SoftReset_ClearInhibit(s32);
extern void SaveMenu_ShowTerminalMessage(T *task, u32 messageId);
extern void Obj_ShowMessageAndWaitForAcknowledge(T *task, u32 messageId, u32 yPlacementOperand);

s32 SaveMenu_WriteSlotTwoWithResultMessage(T *task)
{
    u32 backupLockId;
    s32 writeResult;
    SoftReset_SetInhibit(1);
    FileEntry_SetBackupActivityMarker(1);
    SaveData_PausePlayTime();
    writeResult = SaveMenu_WriteSlotTwoSave(task, &backupLockId);
    SaveMenu_ReleaseWorkBufferAndBackupLock(&backupLockId);
    SaveData_ResumePlayTime();
    FileEntry_SetBackupActivityMarker(0);
    SoftReset_ClearInhibit(1);
    if (writeResult != 0) {
        SaveMenu_ShowTerminalMessage(task, 0x90a7);
    } else {
        Obj_ShowMessageAndWaitForAcknowledge(task, 0x90be, 0x48);
    }
    return writeResult;
}
