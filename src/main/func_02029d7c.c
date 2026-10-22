#include "types.h"
typedef struct { u8 pad0[8]; u8 f8; u8 pad[0x1e9]; u16 b : 9; u16 c : 1; } G;
extern G *data_021289dc;
extern s32 data_0212876c[];
extern s32 func_02086664(s32 a);
s32 func_02029d7c(void)
{
    s32 r;
    if (data_021289dc->c == 0) {
        r = func_02086664(data_021289dc->f8);
        if (r == -1) return -1;
        return r;
    }
    r = func_02086664(data_0212876c[0xe4 / 4]);
    if (r == -1) return -1;
    return r;
}
