#include "event_script_opcode.h"
extern void SaveData_AdjustBoundedIntCounter(s32 a);
s32 EventScript_OpAddClampedSavedValue(EventScriptContext *s, u8 *a) { SaveData_AdjustBoundedIntCounter((s16)(a[2] | (a[3] << 8))); return 0x10; }
