#include "event_script_opcode.h"
extern void Battle_ReleaseCurrentActionList(void);
s32 EventScript_OpReleaseCurrentActionList(EventScriptContext *context, u8 *command) {
    Battle_ReleaseCurrentActionList();
    return 0x10;
}
