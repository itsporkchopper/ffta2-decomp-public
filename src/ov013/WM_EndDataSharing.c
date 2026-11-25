#include "types.h"

typedef struct {
    u8 p0[0x80e];
    u16 fe;
    u8 p810[6];
    u16 f16;
    u8 p18[4];
    u16 f1c;
} B;

extern void WM_SetPortCallback(u32 a, s32 b, s32 c);

s32 WM_EndDataSharing(B *p)
{
    if (p == 0) {
        return 6;
    }
    if (p->fe == 0) {
        return 3;
    }
    WM_SetPortCallback(p->f16, 0, 0);
    p->fe = 0;
    p->f1c = 0;
    return 0;
}
