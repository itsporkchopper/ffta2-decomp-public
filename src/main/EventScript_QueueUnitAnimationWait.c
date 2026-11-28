#include "event_script_opcode.h"
extern void *Unit_ResolveSelector(s32 a);
extern void UnitActor_QueueAnimationWaitByUnit(void);
s32 EventScript_QueueUnitAnimationWait(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    void *p = Unit_ResolveSelector(cmd[2]);
    UnitActor_QueueAnimationWaitByUnit();
    *(void **)(self + 8) = p;
    return 0x1c;
}
