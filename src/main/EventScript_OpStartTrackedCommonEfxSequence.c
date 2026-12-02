#include "event_script_opcode.h"
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern void EfxCommon_StartTrackedSequenceByKey(u32 trackingKey, u32 sequenceSelector);
s32 EventScript_OpStartTrackedCommonEfxSequence(EventScriptContext *scriptContext, u8 *command) {
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    EfxCommon_StartTrackedSequenceByKey(command[2], command[3]);
    return 0x10;
}
