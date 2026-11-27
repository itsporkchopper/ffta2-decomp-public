#include "types.h"
extern struct { u8 pad[0x864]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
BOOL MenuGraphics_IsUnitStripScrollDisplayEnabled(void) {
    return (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b3 * gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b4) != 0;
}
