#include "event_script_opcode.h"
extern u32 EventScript_GetSceneResourceEntryId(void);
extern void EventScript_SetOrClearEntryMapping(u32 a, u32 b);
s32 EventScript_OpSetOrClearCurrentSceneEntryMapping(EventScriptContext *self, u8 *command) {
    EventScript_SetOrClearEntryMapping(EventScript_GetSceneResourceEntryId(), command[2]);
    return 0x10;
}
