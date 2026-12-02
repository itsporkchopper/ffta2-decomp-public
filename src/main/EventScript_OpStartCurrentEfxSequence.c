#include "event_script_opcode.h"
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern void EventScript_SetEffectSignaledUnit(u32 signaledUnit);
extern void Efx_StartCurrentResourceSequence(u32 sequenceSelector);
s32 EventScript_OpStartCurrentEfxSequence(EventScriptContext *self, u8 *command) {
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    EventScript_SetEffectSignaledUnit(0);
    Efx_StartCurrentResourceSequence(command[2]);
    return 0x10;
}
