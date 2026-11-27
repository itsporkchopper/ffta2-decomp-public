#include "types.h"
extern void EventScript_CreateChoiceWindowTask(void *a, void *b, s32 c);
s32 EventScript_OpCreateUnitChoiceWindow(void *a, void *b) { EventScript_CreateChoiceWindowTask(a, b, 0); return 0x13; }
