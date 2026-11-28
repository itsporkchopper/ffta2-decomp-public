#include "event_script_opcode.h"
typedef struct { u32 p0[7]; void (*f1c)(); } S;
extern s32 Battle_PlaceFlaggedRosterUnitsAtEntryTiles(void);
extern void Battle_AreResourceAndActorQueuesEmpty();
s32 EventScript_OpPlaceMarkedRosterUnitsAndWait(EventScriptContext *opcodeContext, u8 *command) {
    S *scriptView = (S *)opcodeContext;
 if (Battle_PlaceFlaggedRosterUnitsAtEntryTiles() != 0) { scriptView->f1c = Battle_AreResourceAndActorQueuesEmpty; return 0x15; }
 return 0x10;
}
