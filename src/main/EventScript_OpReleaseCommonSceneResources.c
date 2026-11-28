#include "event_script_opcode.h"
extern s32 Scene_GetCommonResourceRequestFlag(void);
extern void Scene_ReleaseCommonResources(void);
extern s32 Scene_GetSubmode(void);
extern void MenuGraphics_PollSubTilemapSceneRestart(void);
s32 EventScript_OpReleaseCommonSceneResources(EventScriptContext *opcodeContext, u8 *command)
{
    u32 *scriptView = (u32 *)opcodeContext;
    if (Scene_GetCommonResourceRequestFlag() == 0) return 0x10;
    Scene_ReleaseCommonResources();
    if (Scene_GetSubmode() == 8) return 0x10;
    scriptView[7] = (u32)MenuGraphics_PollSubTilemapSceneRestart;
    return 0x15;
}
