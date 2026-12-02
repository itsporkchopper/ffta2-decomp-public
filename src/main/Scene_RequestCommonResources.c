#include "event_script_scene_state.h"

extern void Sound_UnloadCommonBanks(s32 bankMask);
extern void Sound_RequestCommonBanks(s32 bankMask);
extern void SystemData_LoadTable(s32 idx, s32 b);

s32 Scene_RequestCommonResources(void)
{
    if (gEventScriptSceneTransitionAndResourceStateStorage.commonResourceRequestFlag != 0) {
        return 0;
    }
    Sound_UnloadCommonBanks(4);
    Sound_RequestCommonBanks(2);
    SystemData_LoadTable(3, -1);
    SystemData_LoadTable(2, -1);
    SystemData_LoadTable(0x15, -1);
    SystemData_LoadTable(5, -1);
    SystemData_LoadTable(0x14, -1);
    gEventScriptSceneTransitionAndResourceStateStorage.commonResourceRequestFlag = 1;
    return 1;
}
