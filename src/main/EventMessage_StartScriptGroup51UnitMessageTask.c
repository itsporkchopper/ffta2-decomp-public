#include "types.h"
extern void EventMessage_StartGroup51UnitMessageTask(void *arg, void *unused, s32 flag);
void EventMessage_StartScriptGroup51UnitMessageTask(void *unit, void *b) { EventMessage_StartGroup51UnitMessageTask(unit, b, 1); }
