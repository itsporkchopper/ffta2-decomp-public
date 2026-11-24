#include "types.h"
extern void EventScript_DetachThread(u32 p);
s32 EventScript_OpEndThread(u32 *o) { EventScript_DetachThread(o[1]); return 0x2d; }
