#include "event_script_opcode.h"
extern u16 EventScript_GetSceneResourceEntryId(void);
extern void EventScript_SetPendingSceneResourceEntryId(u32 pendingSceneResourceEntryId);
s32 EventScript_OpSetPendingSceneResourceEntry(EventScriptContext *self, u8 *cmd) {
    u32 id = (u16)(cmd[2] | (cmd[3] << 8));
    if (id == 0) {
        id = EventScript_GetSceneResourceEntryId();
    }
    EventScript_SetPendingSceneResourceEntryId(id);
    return 0x10;
}
