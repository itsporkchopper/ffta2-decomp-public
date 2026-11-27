#include "types.h"
extern void EventScript_CreateUnitRemovalTask(void);
s32 EventScript_OpCreateUnitRemovalTask(void) { EventScript_CreateUnitRemovalTask(); return 0x13; }
