#include "types.h"
extern struct { u32 f0, f4, f8, fc, f10, f14; } data_0212eff8;
BOOL EventMessage_IsSegmentedTextPanelTaskAbsent(void) { return data_0212eff8.f8 == 0; }
