#include "types.h"
extern s32 MenuGraphics_InitializeUnitStripForMode(s32);
s32 MenuGraphics_InitializeCollectedUnitStrip(void) {
    return MenuGraphics_InitializeUnitStripForMode(0);
}
