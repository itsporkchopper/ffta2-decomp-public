#include "types.h"

extern void EventScript_ReleaseResourcesAndResetSelection(s32);
extern void EventScript_DestroyQueueTask(void);
extern void Scene_SetSubmode(s32);
extern void SaveData_ResumePlayTime(void);

void func_020da8f4(void)
{
    EventScript_ReleaseResourcesAndResetSelection(1);
    EventScript_DestroyQueueTask();
    Scene_SetSubmode(0);
    SaveData_ResumePlayTime();
}
