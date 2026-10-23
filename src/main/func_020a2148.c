#pragma opt_propagation off
#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E data_0212f0dc[];
extern u8 data_0212f054[];

extern u32 func_020864ac(E *, u32, void *, u32);
extern u32 func_02002c84(u32, u32);
u16 func_020a2148(u32 i, u32 n) {
    u32 r = func_020864ac(&data_0212f0dc[i], n << 5, data_0212f054, 3);
    return func_02002c84(r - data_0212f0dc[i].a, 0x20);
}
