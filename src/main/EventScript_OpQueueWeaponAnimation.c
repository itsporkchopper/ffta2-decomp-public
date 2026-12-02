#include "event_script_context.h"
extern s32 Unit_ResolveSelector(u32 selector);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern void UnitActor_QueueWeaponTileAnimationByUnit(s32 unit, u32 targetTileX, u32 targetTileY);
extern void UnitActor_QueueAnimationWaitByUnit(s32 unit);
extern s32 Unit_GetDirection(s32 unit);
extern void UnitActor_QueueWeaponAnimationInDirectionByUnit(s32 unit, s32 direction);
extern s32 UnitActor_HasFirstLayerEvent9ByUnit(s32 unit);
static inline BOOL z(s32 unit) { return Unit_GetProperty(unit, 6) == 0; }
s32 EventScript_OpQueueWeaponAnimation(EventScriptContext *opcodeContext, u8 *command) {
    s32 unit = Unit_ResolveSelector(command[2]);
    u32 targetAndWaitMode = command[3];
    if (z(unit)) return 0x10;
    if ((targetAndWaitMode & 1) == 0) {
        UnitActor_QueueWeaponTileAnimationByUnit(unit, command[4], command[5]);
        UnitActor_QueueAnimationWaitByUnit(unit);
    } else {
        u32 direction = command[4];
        if (direction == 0x1f) direction = Unit_GetDirection(unit);
        UnitActor_QueueWeaponAnimationInDirectionByUnit(unit, direction);
        UnitActor_QueueAnimationWaitByUnit(unit);
    }
    opcodeContext->waitValue = unit;
    if (targetAndWaitMode >= 2) { opcodeContext->waitPredicate = UnitActor_HasFirstLayerEvent9ByUnit; return 0x17; }
    return 0x1c;
}
