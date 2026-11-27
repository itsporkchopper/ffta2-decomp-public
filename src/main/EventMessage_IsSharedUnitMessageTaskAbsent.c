#include "types.h"
extern struct { u32 f0, f4, f8, fc, f10, f14; } data_0212eff8;
BOOL EventMessage_IsSharedUnitMessageTaskAbsent(void) { return data_0212eff8.fc == 0; }
