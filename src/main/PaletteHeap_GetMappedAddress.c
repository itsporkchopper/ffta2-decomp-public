#include "types.h"
extern struct { u32 *a; u8 **b; } data_0212f048;
u32 PaletteHeap_GetMappedAddress(u32 x) {
    return x + (u32)*data_0212f048.b + 0x94000 + 0x6800000;
}
