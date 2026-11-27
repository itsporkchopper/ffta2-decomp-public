#include "types.h"
extern struct { u32 f0, f4, f8, fc, f10, f14; } gEventMessageSegmentedTextPanelExitRequested;
void EventScript_RequestInputFadeOutResourceCleanup(void) { gEventMessageSegmentedTextPanelExitRequested.f14 = 0; }
