#include "types.h"
extern struct { u8 pad[0x1b0]; s32 f1b0; } data_02130510;
s32 MenuGraphics_GetUnitStripState(void) {
    return data_02130510.f1b0;
}
