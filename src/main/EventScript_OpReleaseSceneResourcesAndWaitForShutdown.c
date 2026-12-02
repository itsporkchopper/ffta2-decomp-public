#include "event_script_context.h"
extern void Scene_ReleaseCommonResources(void);
extern s32 MenuGraphics_PollShutdownAfterFade(void);
s32 EventScript_OpReleaseSceneResourcesAndWaitForShutdown(EventScriptContext *opcodeContext, u8 *cmd) {
    Scene_ReleaseCommonResources();
    opcodeContext->waitPredicate = MenuGraphics_PollShutdownAfterFade;
    return 0x15;
}
