#include "types.h"

typedef struct {
    u8 pad[0x34];
    u16 f34;
} T;

typedef struct { u16 a, b; } Pt;

extern T data_021209d0;
extern s32 data_021209ec[];

void func_0200decc(s16 *out, u16 *in)
{
    s32 *c;
    if (data_021209d0.f34 == 0) {
        *(Pt *)out = *(Pt *)in;
        *((Pt *)out + 1) = *((Pt *)in + 1);
        return;
    }
    c = data_021209ec;
    out[2] = in[2];
    out[3] = in[3];
    if (in[2] == 0) {
        out[0] = 0;
        out[1] = 0;
        return;
    }
    out[0] = (s64)c[2] * ((s64)(s32)(in[0] << 2) - c[0]) >> 22;
    if (out[0] < 0) {
        out[0] = 0;
    } else if (out[0] > 0xff) {
        out[0] = 0xff;
    }
    out[1] = (s64)c[5] * ((s64)(s32)(in[1] << 2) - c[3]) >> 22;
    if (out[1] < 0) {
        out[1] = 0;
    } else if (out[1] > 0xbf) {
        out[1] = 0xbf;
    }
}
