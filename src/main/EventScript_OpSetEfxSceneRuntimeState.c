#include "event_script_opcode.h"
extern void Efx_SetSceneRuntimeState(u32 a);
s32 EventScript_OpSetEfxSceneRuntimeState(EventScriptContext *s, u8 *a) {
    Efx_SetSceneRuntimeState(a[2] != 0 ? 2 : 1);
    return 0x10;
}
