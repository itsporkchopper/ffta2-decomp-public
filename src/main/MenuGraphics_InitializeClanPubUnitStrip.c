#include "types.h"
extern s32 MenuGraphics_InitializeUnitStripForMode(s32);
s32 MenuGraphics_InitializeClanPubUnitStrip(void) {
    return MenuGraphics_InitializeUnitStripForMode(2);
}
