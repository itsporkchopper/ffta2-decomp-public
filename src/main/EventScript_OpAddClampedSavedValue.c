#include "event_script_opcode.h"
extern void SaveData_AdjustBoundedIntCounter(s32 counterDelta);
s32 EventScript_OpAddClampedSavedValue(EventScriptContext *scriptContext, u8 *command) { SaveData_AdjustBoundedIntCounter((s16)(command[2] | (command[3] << 8))); return 0x10; }
