#include "types.h"

typedef struct {
    u8 pad[0x58];
    u16 f58, f5a;
    u8 f5c, f5d;
    u16 f5e, f60;
    u8 f62, f63;
} T;

extern s32 TP_CalcCalibrateParam(u16 *, u32, u32, u32, u32, u32, u32, u32, u32);

u32 TP_GetUserInfo(u16 *out)
{
    T *t = (T *)0x27ffc80;
    u32 a = t->f58;
    u32 b = t->f5a;
    u32 e = t->f5e;
    u32 g = t->f60;
    u32 c = t->f5c;
    u32 d = t->f5d;
    u32 h = t->f62;
    u32 i = t->f63;
    if ((a == 0 && e == 0 && b == 0 && g == 0) ||
        TP_CalcCalibrateParam(out, a, b, c, d, e, g, h, i) != 0) {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
        out[3] = 0;
        return 1;
    }
    return 1;
}
