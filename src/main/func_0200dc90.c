#include "types.h"

typedef struct {
    u8 pad0[8];
    u16 f8, fa, fc, fe;
    u8 pad10[0x28];
    u16 f38;
} T;

extern T data_021209d0;
extern void func_0200dff0(u32);

u32 func_0200dc90(u16 *out)
{
    u16 a, b, c, d;
    func_0200dff0(1);
    if (data_021209d0.f38 & 1) {
        return 1;
    }
    a = data_021209d0.f8;
    b = data_021209d0.fa;
    c = data_021209d0.fc;
    d = data_021209d0.fe;
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
    return 0;
}
