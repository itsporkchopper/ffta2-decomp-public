#include "event_script_context.h"
extern u32 Unit_ResolveSelector(u32 selector);
extern void UnitActor_QueueAnimationWaitByUnit(s32 unit);
s32 EventScript_QueueUnitAnimationWait(EventScriptContext *opcodeContext, u8 *cmd) {
    u32 unit = Unit_ResolveSelector(cmd[2]);
    UnitActor_QueueAnimationWaitByUnit(unit);
    opcodeContext->waitValue = unit;
    return 0x1c;
}
