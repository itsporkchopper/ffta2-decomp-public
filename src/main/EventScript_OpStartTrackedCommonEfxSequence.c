#include "event_script_opcode.h"
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern void EfxCommon_StartTrackedSequenceByKey(u32 a, u32 b);
s32 EventScript_OpStartTrackedCommonEfxSequence(EventScriptContext *s, u8 *a) {
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    EfxCommon_StartTrackedSequenceByKey(a[2], a[3]);
    return 0x10;
}
