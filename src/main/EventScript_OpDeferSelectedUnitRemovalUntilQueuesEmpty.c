#include "event_script_context.h"
extern s32 Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpDeferSelectedUnitRemovalUntilQueuesEmpty(EventScriptContext *opcodeContext, u8 *command)
{
    opcodeContext->waitPredicate = Battle_AreResourceAndActorQueuesEmpty;
    opcodeContext->waitByte = command[2];
    return 0x1e;
}
