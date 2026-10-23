#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E data_0212f0dc[];
extern u8 data_0212f054[];

extern u32 func_020865d0(E *, u32, void *, u32);
u32 func_020a2190(u32 i, u32 n) {
    if (n == -1) {
        return 0;
    }
    return func_020865d0(&data_0212f0dc[i], n, data_0212f054, 3);
}
