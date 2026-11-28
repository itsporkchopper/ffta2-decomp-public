#include "event_script_opcode.h"
extern s32 EventScript_PlaceUnitFromCompactCommand(u8 *cmd, s32 a);
extern void Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpPlaceUnitAndWaitForActorQueues(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    if (EventScript_PlaceUnitFromCompactCommand(cmd, 1) == 0) {
        return 0x10;
    } else {
        *(void **)(self + 0x1c) = (void *)Battle_AreResourceAndActorQueuesEmpty;
        return 0x15;
    }
}
