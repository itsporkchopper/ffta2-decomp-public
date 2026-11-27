#include "types.h"
extern struct { u8 pad[0x864]; u32 f864; } data_02130510;
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
void MenuGraphics_SuspendUnitStripUpdates(void) {
    data_02130510.f864 |= 0x40;
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
}
