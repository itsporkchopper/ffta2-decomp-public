#include "event_script_opcode.h"
extern void EventScript_RestoreBattleUnitsAndMapObjects(void);
extern void Battle_AreResourceAndActorQueuesEmpty(void);
extern s32 EventScript_SetUnitTilePositionAndTurn(u32 a, u32 b, u32 c, u32 d);
s32 EventScript_OpSetUnitTilePositionAndTurn(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    s32 r;
    if (command[2] == 0xff) {
        EventScript_RestoreBattleUnitsAndMapObjects();
        *(void **)(self + 0x1c) = (void *)Battle_AreResourceAndActorQueuesEmpty;
        return 0x15;
    }
    r = EventScript_SetUnitTilePositionAndTurn(command[2], command[3] & 0xf, (command[3] >> 4) & 0xf, command[4]);
    if (r == 0) return 0x10;
    *(s32 *)(self + 8) = r;
    self[0xc] = 2;
    return 0x1c;
}
