#include "event_script_opcode.h"
extern void MenuWidget_ClearMessageImageOrderAndFlagThunk(s32 messageImageId);
extern void MenuWidget_AssignMessageImageOrderIfAbsentAndSetFlag(s32 messageImageId);
s32 EventScript_OpSetOrClearMessageImageOrderAndFlag(EventScriptContext *self, u8 *cmd) {
    if (cmd[3] != 0) {
        MenuWidget_ClearMessageImageOrderAndFlagThunk(cmd[2]);
    } else {
        MenuWidget_AssignMessageImageOrderIfAbsentAndSetFlag(cmd[2]);
    }
    return 0x10;
}
