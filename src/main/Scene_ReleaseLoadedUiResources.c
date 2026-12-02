#include "types.h"

extern void SystemData_FreeTable(s32 idx);
extern void MsgGroup_Unload(s32 groupNumber);
extern s32 Scene_GetSubmode(void);
extern void Text_ReleaseInlineItemIconResources(s32 inlineItemIconIndex);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);

void Scene_ReleaseLoadedUiResources(void)
{
    SystemData_FreeTable(0x14);
    SystemData_FreeTable(5);
    SystemData_FreeTable(0x15);
    SystemData_FreeTable(2);
    SystemData_FreeTable(3);
    MsgGroup_Unload(0x2f);
    MsgGroup_Unload(0x1e);
    MsgGroup_Unload(0x1f);
    if (Scene_GetSubmode() == 7) {
        Text_ReleaseInlineItemIconResources(0);
    }
    UiTexture_ReleaseAll();
    UiResource_ReleaseAllLoadRequests();
    Scene_NoopUiCleanup();
}
