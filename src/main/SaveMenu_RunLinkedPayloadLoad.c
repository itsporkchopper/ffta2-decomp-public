#include "types.h"

extern void SoftReset_SetInhibit(u32 a);
extern void FileEntry_SetBackupActivityMarker(u32 a);
extern void SaveData_PausePlayTime(void);
extern void SaveData_ResumePlayTime(void);
extern void SoftReset_ClearInhibit(u32 a);
extern void SaveMenu_SetExtraSceneSaveConfirmationFlag(u32 a);
extern u32 SaveMenu_LoadSlotTwoLinkedPayloads(u32 a, void *p);
extern void SaveMenu_ReleaseWorkBufferAndBackupLock(void *p);

u32 SaveMenu_RunLinkedPayloadLoad(u32 a)
{
    u32 r;
    u32 t;
    SoftReset_SetInhibit(1);
    FileEntry_SetBackupActivityMarker(1);
    SaveData_PausePlayTime();
    r = SaveMenu_LoadSlotTwoLinkedPayloads(a, &t);
    SaveMenu_ReleaseWorkBufferAndBackupLock(&t);
    SaveData_ResumePlayTime();
    FileEntry_SetBackupActivityMarker(0);
    SoftReset_ClearInhibit(1);
    SaveMenu_SetExtraSceneSaveConfirmationFlag(0);
    return r;
}
