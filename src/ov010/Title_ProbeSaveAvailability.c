#include "types.h"

extern void SaveData_PausePlayTime(void);
extern void SaveData_ResumePlayTime(void);
extern void func_0210cf14(void);
extern void SaveMenu_ReleaseWorkBufferAndBackupLock(void *a);
extern s32 Title_CheckLinkedSavePayloads(void *a, void *b);
extern s32 Title_CheckSaveDirectoryAvailability(void *a, void *b);

void Title_ProbeSaveAvailability(void *scene, u32 *outLinkedProbePassed, u32 *outDirectoryProbePassed)
{
    u32 ioState;

    SaveData_PausePlayTime();
    *outLinkedProbePassed = 0;
    *outDirectoryProbePassed = 0;
    func_0210cf14();
    if (Title_CheckLinkedSavePayloads(scene, &ioState) == 0) {
        *outLinkedProbePassed = 1;
        func_0210cf14();
    }
    if (Title_CheckSaveDirectoryAvailability(scene, &ioState) == 0) {
        *outDirectoryProbePassed = 1;
    }
    SaveMenu_ReleaseWorkBufferAndBackupLock(&ioState);
    SaveData_ResumePlayTime();
}
