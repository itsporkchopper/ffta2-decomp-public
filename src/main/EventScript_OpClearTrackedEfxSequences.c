#include "types.h"
extern void EfxCommon_ClearTrackedSequenceEntries(void);
s32 EventScript_OpClearTrackedEfxSequences(void) { EfxCommon_ClearTrackedSequenceEntries(); return 0x10; }
