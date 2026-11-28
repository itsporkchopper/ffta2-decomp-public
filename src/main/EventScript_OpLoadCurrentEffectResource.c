#include "event_script_opcode.h"
extern s32 Efx_BeginCurrentResourceLoad(u32 a, u32 b, u32 c);
extern void EventScript_SetEffectLoadRequestAccepted(u32 a);
extern void EventScript_SetSelectionCount(u32 a);
extern void EventScript_ClearSelectionValues(void);
extern s32 Efx_IsCurrentResourceReady(void);
extern s32 Scene_GetCommonResourceRequestFlag(void);
extern void Scene_ReleaseSharedWindowTextures(void);
s32 EventScript_OpLoadCurrentEffectResource(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    u32 b = (Efx_BeginCurrentResourceLoad(command[2], (u16)(command[3] | (command[4] << 8)), command[5]) != 0) ? 1 : 0;
    EventScript_SetEffectLoadRequestAccepted((u8)b);
    EventScript_SetSelectionCount(0);
    EventScript_ClearSelectionValues();
    if (Efx_IsCurrentResourceReady() != 0) return 0x10;
    if (Scene_GetCommonResourceRequestFlag() != 0) Scene_ReleaseSharedWindowTextures();
    *(void **)(self + 0x1c) = (void *)Efx_IsCurrentResourceReady;
    return 0x15;
}
