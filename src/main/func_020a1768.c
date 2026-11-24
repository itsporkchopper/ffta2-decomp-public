#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E data_0212f12c[];
extern u8 data_0212f054[];
extern u32 Scene_GetCurrentId(void);
extern u32 func_020a1810(u32, u32);
extern u32 func_020864ac(E *, u32, void *, u32);
u32 func_020a1768(s32 i, u32 n) {
    n = (n + 15) & ~15;
    if (i == 2) {
        return func_020a1810(i, n);
    }
    if (Scene_GetCurrentId() == 9 && i == 1) {
        i = 8;
    }
    if (i < 8) {
        return func_020864ac(&data_0212f12c[i], n, data_0212f054, 4);
    } else if (i < 13) {
        return func_020864ac(&data_0212f12c[i], n, data_0212f054, 3);
    } else {
        return func_020864ac(&data_0212f12c[i], n, data_0212f054, 6);
    }
}
