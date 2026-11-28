#include "event_script_opcode.h"
extern void EventScript_GetSceneResourceEntryId(void);
extern void MenuWidget_ClearFlaggedEntryDayCountdown(void);
s32 EventScript_OpClearFlaggedEntryDayCountdown(EventScriptContext *self, u8 *cmd) {
    if ((u16)(cmd[2] | (cmd[3] << 8)) == 0) {
        EventScript_GetSceneResourceEntryId();
    }
    MenuWidget_ClearFlaggedEntryDayCountdown();
    return 0x10;
}
