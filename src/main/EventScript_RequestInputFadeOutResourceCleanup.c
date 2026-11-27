#include "types.h"
extern struct { u32 f0, f4, f8, fc, f10, f14; } data_0212eff8;
void EventScript_RequestInputFadeOutResourceCleanup(void) { data_0212eff8.f14 = 0; }
