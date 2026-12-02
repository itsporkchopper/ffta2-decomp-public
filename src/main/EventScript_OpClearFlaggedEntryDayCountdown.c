#include "event_script_opcode.h"
extern u16 EventScript_GetSceneResourceEntryId(void);
extern void MenuWidget_ClearFlaggedEntryDayCountdown(u32 entryId);
s32 EventScript_OpClearFlaggedEntryDayCountdown(EventScriptContext *self, u8 *cmd) {
    u32 id = (u16)(cmd[2] | (cmd[3] << 8));
    if (id == 0) {
        id = EventScript_GetSceneResourceEntryId();
    }
    MenuWidget_ClearFlaggedEntryDayCountdown(id);
    return 0x10;
}
