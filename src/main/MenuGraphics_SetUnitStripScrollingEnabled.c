#include "types.h"
extern struct { u8 pad[0x864]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
void MenuGraphics_SetUnitStripScrollingEnabled(s32 a) {
    if (a != 0) {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b4 = 1;
        return;
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b4 = 0;
}
