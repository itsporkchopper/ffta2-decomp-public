#include "event_script_context.h"
extern s32 EventScript_IsEffectLoadRequestAccepted();
#ifdef BUGFIX
extern void EventScript_SetEffectLoadRequestAccepted(u8 requestAccepted);
#endif
extern void Efx_RequestCurrentHandleReleaseAndReset(void);
extern void EventScript_SetSelectionCount(u32 selectionCount);
extern void EventScript_ClearSelectionValues(void);
extern s32 Scene_GetCommonResourceRequestFlag(void);
extern void Scene_EnsureSharedWindowTextures(void);
extern s32 Scene_FinishSharedWindowTextureRebinding(void);
s32 EventScript_OpReleaseCurrentEffectResource(EventScriptContext *opcodeContext, u8 *command) {
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    Efx_RequestCurrentHandleReleaseAndReset();
#ifdef BUGFIX
    EventScript_SetEffectLoadRequestAccepted(0);
#else
    //! @bug Calling the getter leaves the effect-load acceptance flag set.
    EventScript_IsEffectLoadRequestAccepted(0);
#endif
    EventScript_SetSelectionCount(0);
    EventScript_ClearSelectionValues();
    if (Scene_GetCommonResourceRequestFlag() == 0) return 0x10;
    Scene_EnsureSharedWindowTextures();
    opcodeContext->waitPredicate = Scene_FinishSharedWindowTextureRebinding;
    return 0x15;
}
