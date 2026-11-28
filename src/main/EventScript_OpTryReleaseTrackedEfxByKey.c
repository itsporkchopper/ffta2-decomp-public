#include "event_script_opcode.h"
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern void EfxCommon_TryReleaseTrackedSequenceByKey(u32 a);
s32 EventScript_OpTryReleaseTrackedEfxByKey(EventScriptContext *s, u8 *a) {
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    EfxCommon_TryReleaseTrackedSequenceByKey(a[2]);
    return 0x10;
}
