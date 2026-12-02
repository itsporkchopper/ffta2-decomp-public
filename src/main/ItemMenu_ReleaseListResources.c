#include "types.h"

typedef struct { u32 f0; u32 f4; u32 f8; void (*yieldCallback)(s32); } S;
extern u32 gUiWindowSharedHelpLayoutResource;
extern void UiTextPanel_ReleaseGroup(void);
extern void EventScript_ReleaseChoiceFaceTexture(void);
extern u32 ItemMenu_GetSharedLayoutResource(void);
extern void UiResource_FreeLoadedData(u32);
extern void ItemIcon_UnloadSlot(s32);
extern void SystemData_FreeTable(s32);
extern void ResourceHeap_Shutdown(void);
extern void ResourceHeap_InitDefaultLayout(void);

void ItemMenu_ReleaseListResources(S *task, s32 b)
{
    s32 i;
    if (b == 0) UiTextPanel_ReleaseGroup();
    EventScript_ReleaseChoiceFaceTexture();
    UiResource_FreeLoadedData(ItemMenu_GetSharedLayoutResource());
    if (b == 0) {
        UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
        gUiWindowSharedHelpLayoutResource = 0;
    }
    if (b == 0) {
        i = 0;
        goto cond;
    body:
        ItemIcon_UnloadSlot(i);
        i++;
    cond:
        if (i < 3) goto body;
        ItemIcon_UnloadSlot(3);
    }
    if (b != 0) return;
    SystemData_FreeTable(0x19);
    SystemData_FreeTable(0x1a);
    ResourceHeap_Shutdown();
    task->yieldCallback(1);
    ResourceHeap_InitDefaultLayout();
}
