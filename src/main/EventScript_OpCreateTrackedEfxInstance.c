#include "event_script_opcode.h"
#include "efx_pool_shared_state.h"
extern s32 EventScript_GetSelectionCount(void);
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern s32 EventScript_GetSelectionValue(u32 selectionIndex);
extern s32 Unit_ResolveSelector(u32 selector);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern void EventScript_SetSelectionCount(u32 selectionCount);
extern void EventScript_ClearSelectionValues(void);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 EventScript_OpCreateTrackedEfxInstance(EventScriptContext *scriptContext, u8 *command) {
    EfxInstanceCreationRequest efxRequest;
    s32 selectionCount = EventScript_GetSelectionCount();
    s32 k; u8 i;
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    MI_CpuFill8(&efxRequest, 0, sizeof(efxRequest));
    efxRequest.creationMode = command[3];
    efxRequest.skipCompletionWait = 1;
    efxRequest.useTrackedSlot = 1;
    efxRequest.trackingKey = command[2];
    if (efxRequest.creationMode == 1) {
        i = 0;
        efxRequest.countOrTileX = selectionCount - 1;
        efxRequest.primaryBattleSlot = Unit_GetProperty(Unit_ResolveSelector(EventScript_GetSelectionValue(i)), 2);
        i++;
        k = 0;
        goto cond;
    body:
        efxRequest.payload[k] = Unit_GetProperty(Unit_ResolveSelector(EventScript_GetSelectionValue(i)), 2);
        i++;
        k++;
    cond:
        if (k < efxRequest.countOrTileX) goto body;
    } else {
        efxRequest.countOrTileX = EventScript_GetSelectionValue(0);
        efxRequest.payload[0] = EventScript_GetSelectionValue(1);
    }
    Efx_CreateRequestedCurrentOrTrackedInstance(&efxRequest);
    EventScript_SetSelectionCount(0);
    EventScript_ClearSelectionValues();
    return 0x10;
}
