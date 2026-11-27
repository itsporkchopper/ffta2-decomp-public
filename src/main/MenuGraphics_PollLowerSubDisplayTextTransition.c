#include "types.h"
extern struct { u32 pad[5]; s32 f14; u32 pad2; s32 f1c; s32 f20; } data_02130174;
s32 MenuGraphics_PollLowerSubDisplayTextTransition(void)
{
    if (data_02130174.f20 == 0) {
        return 0;
    }
    if (data_02130174.f14 == 4) {
        return 1;
    }
    data_02130174.f20 = 0;
    return 2;
}
