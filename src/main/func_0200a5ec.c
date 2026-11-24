#include "types.h"
extern struct { u32 a; u32 b; } *data_021208c0;
extern void DC_InvalidateRange(void *, u32);
u32 func_0200a5ec(void) {
    DC_InvalidateRange(&data_021208c0->b, 4);
    return data_021208c0->b;
}
