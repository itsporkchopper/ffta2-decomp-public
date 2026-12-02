#include "event_script_context.h"
extern s32 EventScript_PlaceUnitFromCompactCommand(u8 *cmd, u32 hasAssignedSelectorByte);
extern BOOL Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpPlaceConfiguredUnitAndWait(EventScriptContext *opcodeContext, u8 *command) {
 s32 unitPlaced = EventScript_PlaceUnitFromCompactCommand(command, 0);
 if (unitPlaced == 0) { return 0x10; } else { opcodeContext->waitPredicate = Battle_AreResourceAndActorQueuesEmpty; return 0x15; }
}
