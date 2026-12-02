#include "event_script_opcode.h"
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern void EfxCommon_TryReleaseTrackedSequenceByKey(u32 trackingKey);
s32 EventScript_OpTryReleaseTrackedEfxByKey(EventScriptContext *scriptContext, u8 *command) {
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    EfxCommon_TryReleaseTrackedSequenceByKey(command[2]);
    return 0x10;
}
