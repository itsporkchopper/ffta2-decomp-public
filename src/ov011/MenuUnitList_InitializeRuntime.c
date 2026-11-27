#include "types.h"

typedef struct {
    u16 lifecycleState;
} MenuUnitLifecycleAccess;

extern MenuUnitLifecycleAccess gMenuUnitListRuntimeHeader;
extern void MI_CpuFill8(void *, s32, s32);
extern void Graphics_ConfigureDisplayLayout(s32);
extern void GraphicsHeap_Init(s32);
extern void Scene_InitializeUiResources(s32);
extern void Msg_LoadGroup(s32, s32, s32);
extern s32 PartyMenu_GetEntryMode(void);
extern void Scene_BeginSharedResourceLoads(s32);
extern void SystemData_LoadTable(s32, s32);

void MenuUnitList_InitializeRuntime(void) {
    MI_CpuFill8(&gMenuUnitListRuntimeHeader, 0, 0x14c);
    gMenuUnitListRuntimeHeader.lifecycleState = 1;
    Graphics_ConfigureDisplayLayout(2);
    GraphicsHeap_Init(3);
    Scene_InitializeUiResources(3);
    Msg_LoadGroup(5, 0x34, 0);
    if (PartyMenu_GetEntryMode() == 5) {
        Msg_LoadGroup(5, 0x32, 0);
    }
    Scene_BeginSharedResourceLoads(3);
    if (PartyMenu_GetEntryMode() == 5) {
        SystemData_LoadTable(0xc, -1);
    }
}
