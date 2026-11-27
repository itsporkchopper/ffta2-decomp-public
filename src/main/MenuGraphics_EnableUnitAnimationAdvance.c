#include "types.h"
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; } data_02130174;
extern struct { u8 pad[0x56d8]; u32 f56d8; } *data_0213050c;
void MenuGraphics_EnableUnitAnimationAdvance(void) {
    if (data_02130174.fc == 0 || data_02130174.f14 == 0 || data_02130174.f14 == 6) return;
    data_0213050c->f56d8 = 1;
}
