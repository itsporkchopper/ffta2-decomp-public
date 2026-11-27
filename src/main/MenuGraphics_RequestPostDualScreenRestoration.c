#include "types.h"
extern struct { u8 pad[0x14]; s32 f14; u8 pad2[0x14]; s32 f2c; } data_02130174;
void MenuGraphics_RequestPostDualScreenRestoration(void) {
    data_02130174.f14 = 9;
    data_02130174.f2c = 0;
}
