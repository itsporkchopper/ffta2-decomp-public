#include "event_script_opcode.h"
extern void EventScript_GetSceneResourceEntryId(void);
extern void EventScript_SetPendingSceneResourceEntryId(void);
s32 EventScript_OpSetPendingSceneResourceEntry(EventScriptContext *self, u8 *cmd) {
    if ((u16)(cmd[2] | (cmd[3] << 8)) == 0) {
        EventScript_GetSceneResourceEntryId();
    }
    EventScript_SetPendingSceneResourceEntryId();
    return 0x10;
}
