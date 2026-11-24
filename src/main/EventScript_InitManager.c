#include "types.h"
extern void *gEventScriptManagerControl;
extern void *Mem_AllocFromHeap();
extern void MI_CpuFill8();
extern void EventScript_ResetThreadSlots();
extern s32 Scene_GetCurrentId();
extern void EventScript_SetOriginSceneId();
void EventScript_InitManager(void)
{
    if (gEventScriptManagerControl != 0) return;
    gEventScriptManagerControl = Mem_AllocFromHeap(2, 0x49c, 2, 1);
    MI_CpuFill8(gEventScriptManagerControl, 0, 0x49c);
    EventScript_ResetThreadSlots();
    EventScript_SetOriginSceneId(Scene_GetCurrentId());
}
