#include "types.h"
extern struct { u8 pad[0x1b0]; s32 f1b0; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
s32 MenuGraphics_GetUnitStripState(void) {
    return gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b0;
}
