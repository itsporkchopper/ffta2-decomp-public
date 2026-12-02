#include "event_script_context.h"
extern s32 Efx_BeginCurrentResourceLoad(u32 kind, u32 b, u32 sequenceResourceIndex);
extern void EventScript_SetEffectLoadRequestAccepted(u32 requestAccepted);
extern void EventScript_SetSelectionCount(u32 selectionCount);
extern void EventScript_ClearSelectionValues(void);
extern BOOL Efx_IsCurrentResourceReady(void);
extern s32 Scene_GetCommonResourceRequestFlag(void);
extern void Scene_ReleaseSharedWindowTextures(void);
s32 EventScript_OpLoadCurrentEffectResource(EventScriptContext *opcodeContext, u8 *command) {
    u32 requestAccepted = (Efx_BeginCurrentResourceLoad(command[2], (u16)(command[3] | (command[4] << 8)), command[5]) != 0) ? 1 : 0;
    EventScript_SetEffectLoadRequestAccepted((u8)requestAccepted);
    EventScript_SetSelectionCount(0);
    EventScript_ClearSelectionValues();
    if (Efx_IsCurrentResourceReady() != 0) return 0x10;
    if (Scene_GetCommonResourceRequestFlag() != 0) Scene_ReleaseSharedWindowTextures();
    opcodeContext->waitPredicate = Efx_IsCurrentResourceReady;
    return 0x15;
}
