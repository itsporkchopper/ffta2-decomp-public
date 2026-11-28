#include "event_script_opcode.h"
extern u32 EventScript_GetSelectionCount(void);
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern void MI_CpuFill8(void *d, u32 v, u32 n);
extern u32 EventScript_GetSelectionValue(u32 a);
extern u32 Unit_ResolveSelector(u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern void EventScript_SetEffectSignaledUnit(u32 a);
extern void Efx_CreateRequestedCurrentOrTrackedInstance(void *a);
extern void EventScript_SetSelectionCount(u32 a);
extern void EventScript_ClearSelectionValues(void);
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
s32 EventScript_OpCreateSelectedEfxInstance(EventScriptContext *self, u8 *command) {
    u8 buf[0x12];
    u8 first = 1;
    s32 j;
    u8 i;
    u32 n;
    u32 t;
    n = EventScript_GetSelectionCount();
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    MI_CpuFill8(buf, 0, 0x12);
    t = command[2] & 0xf;
    if (t == 4) {
        first = 0;
        t = 1;
    }
    buf[0] = t;
    buf[2] = (command[2] >> 4) & 1;
    if (buf[0] == 1) {
        i = 0;
        if (first != 0) {
            buf[5] = n - 1;
            buf[1] = Unit_GetProperty(Unit_ResolveSelector(EventScript_GetSelectionValue(i)), 2);
            i = (i + 1) & 0xff;
        } else {
            buf[1] = 0xff;
            buf[5] = n;
        }
        j = 0;
        goto cond;
    body:
        (buf + 6)[j] = Unit_GetProperty(Unit_ResolveSelector(EventScript_GetSelectionValue(i)), 2);
        i = (i + 1) & 0xff;
        j++;
    cond:
        if (j < ((volatile u8 *)buf)[5]) goto body;
    } else {
        buf[5] = EventScript_GetSelectionValue(0);
        buf[6] = EventScript_GetSelectionValue(1);
    }
    EventScript_SetEffectSignaledUnit(0);
    Efx_CreateRequestedCurrentOrTrackedInstance(buf);
    EventScript_SetSelectionCount(0);
    EventScript_ClearSelectionValues();
    return 0x10;
}
