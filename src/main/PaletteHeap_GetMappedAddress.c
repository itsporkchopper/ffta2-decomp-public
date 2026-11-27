#include "types.h"
extern struct { u32 *a; u8 **b; } gGraphicsHeapRuntimeState;
u32 PaletteHeap_GetMappedAddress(u32 x) {
    return x + (u32)*gGraphicsHeapRuntimeState.b + 0x94000 + 0x6800000;
}
