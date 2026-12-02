#include "event_script_opcode.h"
extern void StaffRoll_SetReturnToTitle(s32 returnToTitle);
s32 EventScript_OpSetStaffRollReturnToTitle(EventScriptContext *context, u8 *command) {
    StaffRoll_SetReturnToTitle(1);
    return 0x10;
}
