#include "types.h"
extern struct { u8 pad[0x864]; u32 f864; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
void MenuGraphics_ResumeUnitStripUpdates(void) {
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f864 &= ~0x40;
    MenuGraphics_EnableUnitAnimationAdvance();
}
