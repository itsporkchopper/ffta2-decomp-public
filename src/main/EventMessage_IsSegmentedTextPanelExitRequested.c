#include "types.h"
extern struct { u32 f0, f4, f8, fc, f10, f14; } gEventMessageSegmentedTextPanelExitRequested;
u32 EventMessage_IsSegmentedTextPanelExitRequested(void) { return gEventMessageSegmentedTextPanelExitRequested.f0; }
