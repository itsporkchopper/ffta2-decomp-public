#include "types.h"

extern struct { u8 pad[9]; u8 f9; } gEventScriptSceneTransitionAndResourceStateStorage;
extern void Sound_UnloadCommonBanks(s32 a);
extern void Sound_RequestCommonBanks(s32 a);
extern void SystemData_LoadTable(s32 a, s32 b);

s32 Scene_RequestCommonResources(void)
{
    if (gEventScriptSceneTransitionAndResourceStateStorage.f9 != 0) {
        return 0;
    }
    Sound_UnloadCommonBanks(4);
    Sound_RequestCommonBanks(2);
    SystemData_LoadTable(3, -1);
    SystemData_LoadTable(2, -1);
    SystemData_LoadTable(0x15, -1);
    SystemData_LoadTable(5, -1);
    SystemData_LoadTable(0x14, -1);
    gEventScriptSceneTransitionAndResourceStateStorage.f9 = 1;
    return 1;
}
