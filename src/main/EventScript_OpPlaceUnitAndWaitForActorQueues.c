#include "event_script_context.h"
extern s32 EventScript_PlaceUnitFromCompactCommand(u8 *cmd, s32 flag);
extern s32 Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpPlaceUnitAndWaitForActorQueues(EventScriptContext *opcodeContext, u8 *cmd) {
    if (EventScript_PlaceUnitFromCompactCommand(cmd, 1) == 0) {
        return 0x10;
    } else {
        opcodeContext->waitPredicate = Battle_AreResourceAndActorQueuesEmpty;
        return 0x15;
    }
}
