#include "types.h"
extern struct { u8 pad[0x864]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; } data_02130510;
BOOL MenuGraphics_IsUnitStripScrollDisplayEnabled(void) {
    return (data_02130510.b3 * data_02130510.b4) != 0;
}
