#include "types.h"
extern struct { u8 pad[0x6d8]; u8 f6d8; u8 f6d9; u8 f6da; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
void MenuGraphics_BeginUnitStripMarkerDrop(void) {
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d8 = 0xc0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6da = 0xc8;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d9 = 1;
}
