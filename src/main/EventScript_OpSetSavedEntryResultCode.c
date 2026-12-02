#include "event_script_opcode.h"
extern void MenuWidget_SetSavedEntryResultCode(u32 entryId, u32 resultCode);
s32 EventScript_OpSetSavedEntryResultCode(EventScriptContext *scriptContext, u8 *command) {
    MenuWidget_SetSavedEntryResultCode((u16)(command[2] | (command[3] << 8)), command[4]);
    return 0x10;
}
