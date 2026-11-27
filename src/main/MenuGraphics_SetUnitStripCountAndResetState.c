#pragma opt_propagation off
#include "types.h"
extern struct { u8 pad[0x6d7]; u8 f6d7; u8 f6d8; u8 f6d9; u8 f6da; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern void MenuGraphics_RefreshUnitStripFlagBits(void);
void MenuGraphics_SetUnitStripCountAndResetState(u8 a) {
    u8 t = 0xc0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d7 = a;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d8 = 0xc8;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6da = t;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d9 = t - 0xc1;
    MenuGraphics_RefreshUnitStripFlagBits();
}
