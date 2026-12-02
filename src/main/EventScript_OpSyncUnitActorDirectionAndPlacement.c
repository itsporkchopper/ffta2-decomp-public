#include "event_script_opcode.h"
extern void EventScript_SyncActorDirectionsAndPlacements(void);
extern u32 Unit_ResolveSelector(u32 selector);
extern void EventScript_SyncUnitActorDirectionAndPlacement(u32 unit);
s32 EventScript_OpSyncUnitActorDirectionAndPlacement(EventScriptContext *self, u8 *command) {
    if (command[2] == 0xff) {
        EventScript_SyncActorDirectionsAndPlacements();
    } else {
        EventScript_SyncUnitActorDirectionAndPlacement(Unit_ResolveSelector(command[2]));
    }
    return 0x10;
}
