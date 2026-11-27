#include "types.h"

extern void func_02093b84(s32);
extern void EventScript_DestroyQueueTask(void);
extern void Scene_SetSubmode(s32);
extern void SaveData_ResumePlayTime(void);

void func_020da8f4(void)
{
    func_02093b84(1);
    EventScript_DestroyQueueTask();
    Scene_SetSubmode(0);
    SaveData_ResumePlayTime();
}
