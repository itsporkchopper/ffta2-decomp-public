#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E data_0212f0dc[];
extern u8 data_0212f054[];

extern u32 func_020865d0(E *, u32, void *, u32);
u32 func_020a21c8(u32 i, u32 n) {
    return func_020865d0(&data_0212f0dc[i], data_0212f0dc[i].a + (n << 5), data_0212f054, 3);
}
