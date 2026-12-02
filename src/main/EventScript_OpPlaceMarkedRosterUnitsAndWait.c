#include "event_script_context.h"
extern s32 Battle_PlaceFlaggedRosterUnitsAtEntryTiles(void);
extern BOOL Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpPlaceMarkedRosterUnitsAndWait(EventScriptContext *opcodeContext, u8 *command) {
 if (Battle_PlaceFlaggedRosterUnitsAtEntryTiles() != 0) { opcodeContext->waitPredicate = Battle_AreResourceAndActorQueuesEmpty; return 0x15; }
 return 0x10;
}
