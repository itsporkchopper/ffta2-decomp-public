#include "event_script_opcode.h"
#include "efx_pool_shared_state.h"
extern u32 EventScript_GetSelectionCount(void);
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 EventScript_GetSelectionValue(u32 selectionIndex);
extern u32 Unit_ResolveSelector(u32 selector);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern void EventScript_SetEffectSignaledUnit(u32 signaledUnit);
extern void EventScript_SetSelectionCount(u32 selectionCount);
extern void EventScript_ClearSelectionValues(void);
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
s32 EventScript_OpCreateSelectedEfxInstance(EventScriptContext *self, u8 *command) {
    EfxInstanceCreationRequest request;
    u8 firstSelectionIsPrimary = 1;
    s32 j;
    u8 i;
    u32 selectionCount;
    u32 creationMode;
    selectionCount = EventScript_GetSelectionCount();
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    MI_CpuFill8(&request, 0, sizeof(request));
    creationMode = command[2] & 0xf;
    if (creationMode == 4) {
        firstSelectionIsPrimary = 0;
        creationMode = 1;
    }
    request.creationMode = creationMode;
    request.skipCompletionWait = (command[2] >> 4) & 1;
    if (request.creationMode == 1) {
        i = 0;
        if (firstSelectionIsPrimary != 0) {
            request.countOrTileX = selectionCount - 1;
            request.primaryBattleSlot = Unit_GetProperty(Unit_ResolveSelector(EventScript_GetSelectionValue(i)), 2);
            i = (i + 1) & 0xff;
        } else {
            request.primaryBattleSlot = 0xff;
            request.countOrTileX = selectionCount;
        }
        j = 0;
        goto cond;
    body:
        request.payload[j] = Unit_GetProperty(Unit_ResolveSelector(EventScript_GetSelectionValue(i)), 2);
        i = (i + 1) & 0xff;
        j++;
    cond:
        if (j < ((volatile EfxInstanceCreationRequest *)&request)->countOrTileX) goto body;
    } else {
        request.countOrTileX = EventScript_GetSelectionValue(0);
        request.payload[0] = EventScript_GetSelectionValue(1);
    }
    EventScript_SetEffectSignaledUnit(0);
    Efx_CreateRequestedCurrentOrTrackedInstance(&request);
    EventScript_SetSelectionCount(0);
    EventScript_ClearSelectionValues();
    return 0x10;
}
