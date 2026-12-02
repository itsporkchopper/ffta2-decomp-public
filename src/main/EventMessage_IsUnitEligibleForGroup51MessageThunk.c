#include "types.h"
extern BOOL EventMessage_IsUnitEligibleForGroup51Message(u32 unit);
s32 EventMessage_IsUnitEligibleForGroup51MessageThunk(u32 o) { return EventMessage_IsUnitEligibleForGroup51Message(o); }
