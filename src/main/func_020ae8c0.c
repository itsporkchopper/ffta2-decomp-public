#include "types.h"
typedef struct { s8 b[11]; } T;
extern T data_0211a980;
typedef struct { u8 pad[0x76e]; u8 f76e; u8 f76f; } G;
extern G data_02130510;
extern struct { s32 w; u8 pad[0x24]; } data_02130ca0[];
extern void func_020883f4(s32, s32, s32);
#pragma opt_strength_reduction off
s32 func_020ae8c0(void) {
    T t = data_0211a980;
    s32 cur;
    s32 prev;
    s32 d;
    u8 idx;
    u8 nx;
    s32 i;
    idx = data_02130510.f76f;
    cur = t.b[idx];
    if (data_02130510.f76e == 0) return 0;
    if (idx != 0) prev = t.b[idx - 1]; else prev = 0;
    nx = ++data_02130510.f76f;
    if (nx < 10) {
        func_020883f4(0, 0, cur);
        func_020883f4(1, 0, cur);
        func_020883f4(2, -4, cur);
        i = 0;
        d = 0x4a000 - prev;
        goto c1;
    b1:
        data_02130ca0[i].w = d;
        i++;
    c1:
        if (i < ((volatile G *)&data_02130510)->f76e) goto b1;
        return 1;
    }
    func_020883f4(0, 0, 0);
    func_020883f4(1, 0, 0);
    func_020883f4(2, -4, 0);
    d = 0x4a000;
    i = 0;
    goto c2;
b2:
    data_02130ca0[i].w = d;
    i++;
c2:
    if (i < ((volatile G *)&data_02130510)->f76e) goto b2;
    return 0;
}
