#include "types.h"
extern struct { u8 pad[0x6d8]; u8 f6d8; u8 f6d9; u8 f6da; } data_02130510;
void MenuGraphics_BeginUnitStripMarkerDrop(void) {
    data_02130510.f6d8 = 0xc0;
    data_02130510.f6da = 0xc8;
    data_02130510.f6d9 = 1;
}
