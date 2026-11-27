#include "types.h"
extern struct { u32 f0, f4, f8, fc, f10, f14; } gEventMessageSegmentedTextPanelExitRequested;
BOOL EventMessage_IsSegmentedTextPanelTaskAbsent(void) { return gEventMessageSegmentedTextPanelExitRequested.f8 == 0; }
