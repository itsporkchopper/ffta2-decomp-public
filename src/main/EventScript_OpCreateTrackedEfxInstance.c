#include "event_script_opcode.h"
extern s32 EventScript_GetSelectionCount(void);
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern s32 EventScript_GetSelectionValue(u32 i);
extern s32 Unit_ResolveSelector(u32 a);
extern s32 Unit_GetProperty(s32 o, s32 m);
extern void Efx_CreateRequestedCurrentOrTrackedInstance(void *p);
extern void EventScript_SetSelectionCount(u32 a);
extern void EventScript_ClearSelectionValues(void);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 EventScript_OpCreateTrackedEfxInstance(EventScriptContext *scriptContext, u8 *command) {
    u8 buf[0x12];
    s32 n = EventScript_GetSelectionCount();
    s32 k; u8 i;
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    MI_CpuFill8(buf, 0, 0x12);
    buf[0] = command[3];
    buf[2] = 1;
    buf[3] = 1;
    buf[4] = command[2];
    if (buf[0] == 1) {
        i = 0;
        buf[5] = n - 1;
        buf[1] = Unit_GetProperty(Unit_ResolveSelector(EventScript_GetSelectionValue(i)), 2);
        i++;
        k = 0;
        goto cond;
    body:
        (buf + 6)[k] = Unit_GetProperty(Unit_ResolveSelector(EventScript_GetSelectionValue(i)), 2);
        i++;
        k++;
    cond:
        if (k < buf[5]) goto body;
    } else {
        buf[5] = EventScript_GetSelectionValue(0);
        buf[6] = EventScript_GetSelectionValue(1);
    }
    Efx_CreateRequestedCurrentOrTrackedInstance(buf);
    EventScript_SetSelectionCount(0);
    EventScript_ClearSelectionValues();
    return 0x10;
}
