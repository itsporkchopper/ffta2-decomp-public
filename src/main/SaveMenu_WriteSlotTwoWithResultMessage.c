#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;

extern void SoftReset_SetInhibit(s32);
extern void func_0201f698(s32);
extern void SaveData_PausePlayTime(void);
extern s32 SaveMenu_WriteSlotTwoSave(T *t, u32 *h);
extern void SaveMenu_ReleaseWorkBufferAndBackupLock(u32 *h);
extern void SaveData_ResumePlayTime(void);
extern void SoftReset_ClearInhibit(s32);
extern void SaveMenu_ShowTerminalMessage(T *t, u32 a);
extern void Obj_ShowMessageAndWaitForAcknowledge(T *t, u32 a, u32 b);

s32 SaveMenu_WriteSlotTwoWithResultMessage(T *t)
{
    u32 h;
    s32 r;
    SoftReset_SetInhibit(1);
    func_0201f698(1);
    SaveData_PausePlayTime();
    r = SaveMenu_WriteSlotTwoSave(t, &h);
    SaveMenu_ReleaseWorkBufferAndBackupLock(&h);
    SaveData_ResumePlayTime();
    func_0201f698(0);
    SoftReset_ClearInhibit(1);
    if (r != 0) {
        SaveMenu_ShowTerminalMessage(t, 0x90a7);
    } else {
        Obj_ShowMessageAndWaitForAcknowledge(t, 0x90be, 0x48);
    }
    return r;
}
