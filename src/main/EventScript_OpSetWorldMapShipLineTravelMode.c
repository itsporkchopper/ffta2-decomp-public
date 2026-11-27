#include "types.h"
extern void EventScript_SetWorldMapShipLineTravelMode(u32 a);
s32 EventScript_OpSetWorldMapShipLineTravelMode(void *s, u8 *a) { EventScript_SetWorldMapShipLineTravelMode(a[2]); return 0x10; }
