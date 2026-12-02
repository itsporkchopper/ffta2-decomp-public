#include "event_script_context.h"
extern void EventScript_RestoreBattleUnitsAndMapObjects(void);
extern s32 Battle_AreResourceAndActorQueuesEmpty(void);
extern s32 EventScript_SetUnitTilePositionAndTurn(u32 selector, u32 x, u32 y, u32 direction);
s32 EventScript_OpSetUnitTilePositionAndTurn(EventScriptContext *opcodeContext, u8 *command) {
    s32 queuedTurnUnit;
    if (command[2] == 0xff) {
        EventScript_RestoreBattleUnitsAndMapObjects();
        opcodeContext->waitPredicate = Battle_AreResourceAndActorQueuesEmpty;
        return 0x15;
    }
    queuedTurnUnit = EventScript_SetUnitTilePositionAndTurn(command[2], command[3] & 0xf, (command[3] >> 4) & 0xf, command[4]);
    if (queuedTurnUnit == 0) return 0x10;
    opcodeContext->waitValue = queuedTurnUnit;
    opcodeContext->waitByte = 2;
    return 0x1c;
}
