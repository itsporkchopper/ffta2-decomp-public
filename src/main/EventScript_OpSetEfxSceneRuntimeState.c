#include "event_script_opcode.h"
extern void Efx_SetSceneRuntimeState(u32 sceneRuntimeState);
s32 EventScript_OpSetEfxSceneRuntimeState(EventScriptContext *scriptContext, u8 *command) {
    Efx_SetSceneRuntimeState(command[2] != 0 ? 2 : 1);
    return 0x10;
}
