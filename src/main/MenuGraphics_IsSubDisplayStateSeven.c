#include "types.h"
extern struct { u8 pad[0x14]; s32 f14; } data_02130174;
s32 MenuGraphics_IsSubDisplayStateSeven(void) {
    return data_02130174.f14 == 7;
}
