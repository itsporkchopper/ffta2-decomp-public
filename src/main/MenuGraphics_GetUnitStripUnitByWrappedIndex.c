#include "types.h"
extern struct { u8 pad[0x76c]; u8 f76c; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern s32 gMenuGraphicsCollectedUnitStripUnits[];
s32 MenuGraphics_GetUnitStripUnitByWrappedIndex(s32 a) {
    return gMenuGraphicsCollectedUnitStripUnits[a % gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76c];
}
