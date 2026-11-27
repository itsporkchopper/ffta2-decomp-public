#include "types.h"

extern void Curve_RelocateLinearChannelTables(void *, s32);

u8 *Curve_RelocateColorTables(u8 *self, s32 a) {
    Curve_RelocateLinearChannelTables(self, a);
    Curve_RelocateLinearChannelTables(self + 0x10, a);
    Curve_RelocateLinearChannelTables(self + 0x20, a);
    Curve_RelocateLinearChannelTables(self + 0x30, a);
    return self + 0x44;
}
