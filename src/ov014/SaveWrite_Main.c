#include "scene_runtime_tasks.h"

extern void SoftReset_SetInhibit(s32 n);
extern void FileEntry_SetBackupActivityMarker(s32 backupActivityMarker);
extern void SaveData_PausePlayTime(void);
extern s32 Mem_AllocFromHeap(s32 heapId, s32 size, s32 unusedParameter, s32 fromFront);
extern s32 SaveWrite_WriteSlot(void *self, s32 workBuffer, u16 *out);
extern void OS_ReleaseLockID(u32 a);
extern void Mem_Free(s32 ptr);
extern void SaveData_ResumePlayTime(void);
extern void SoftReset_ClearInhibit(s32 n);
extern void SaveMenu_ShowTerminalMessage(void *self, s32 messageId);
extern void SaveWrite_ShowMessageWaitInput(void *self, u32 messageId, s16 w);
extern void Rand_Init(void);

void SaveWrite_Main(void *self)
{
    u16 backupLockId;
    SceneRuntimeTaskControl *runtimeTaskTable;
    s32 workBuffer;
    s32 writeResult;
    runtimeTaskTable = Scene_GetRuntimeTaskTable();
    SoftReset_SetInhibit(1);
    FileEntry_SetBackupActivityMarker(1);
    SaveData_PausePlayTime();
    workBuffer = Mem_AllocFromHeap(5, 0x69c8, 3, 1);
    writeResult = SaveWrite_WriteSlot(self, workBuffer, &backupLockId);
    OS_ReleaseLockID(backupLockId);
    backupLockId = 0;
    Mem_Free(workBuffer);
    SaveData_ResumePlayTime();
    FileEntry_SetBackupActivityMarker(0);
    SoftReset_ClearInhibit(1);
    if (writeResult != 0) {
        SaveMenu_ShowTerminalMessage(self, 0x90a7);
    } else {
        SaveWrite_ShowMessageWaitInput(self, 0x90be, 0x48);
    }
    Rand_Init();
    runtimeTaskTable->taskHandles[SCENE_TASK_MENU_OR_SAVE_WRITE] = 0;
}
