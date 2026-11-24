#include "types.h"
extern void EventScript_KillThreads();
s32 EventScript_OpKillThreads() { EventScript_KillThreads(); return 0x10; }
