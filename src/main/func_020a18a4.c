#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E data_0212f12c[];
extern u8 data_0212f054[];
extern u32 Scene_GetCurrentId(void);
extern u32 func_020865d0(E *, u32, void *, u32);
u32 func_020a18a4(s32 i, u32 *p) {
    u32 r;
    if (Scene_GetCurrentId() == 9 && i == 1) {
        i = 8;
    }
    if (i < 8) {
        r = func_020865d0(&data_0212f12c[i], *p, data_0212f054, 4);
    } else if (i < 13) {
        r = func_020865d0(&data_0212f12c[i], *p, data_0212f054, 3);
    } else {
        r = func_020865d0(&data_0212f12c[i], *p, data_0212f054, 6);
    }
    if (r != 0) {
        *p = -1;
    }
    return r;
}
