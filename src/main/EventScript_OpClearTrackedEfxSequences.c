#include "event_script_opcode.h"
extern void EfxCommon_ClearTrackedSequenceEntries(void);
s32 EventScript_OpClearTrackedEfxSequences(EventScriptContext *context, u8 *command) { EfxCommon_ClearTrackedSequenceEntries(); return 0x10; }
