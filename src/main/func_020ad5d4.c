#include "types.h"
typedef struct { u32 f0; s16 f4; u8 p6[4]; s16 fa; s16 fc; u8 pe[2]; u8 f10[0x1d]; u8 fl : 1; u8 pad[2]; } Slot;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; } data_02130174;
extern struct { Slot s[9]; s32 f1b0; u8 pad[0x6c0 - 0x1b4]; u8 f6c0; u8 pad2[0x15]; u8 f6d6; } data_02130510;
extern s16 data_0211d2bc[];
extern void func_02009594(void *, s32, s32);
extern s32 func_02061414(s32, s32);
extern void func_02061300(void *, s32, s32);
extern s32 func_020a5e30(u32, void *, s32);
extern void func_020a5e60(u32);
extern void func_020a5dec(void *);
extern u32 func_020b4e18(u32, s32);
extern s32 func_02002c84(s32, s32);
extern void func_020a6c08(void *, u32);
extern void func_020ac4c8(s32);
#pragma opt_strength_reduction off
s32 func_020ad5d4(s32 a) {
    s32 buf[9];
    s32 n;
    s32 i;
    func_02009594(buf, 0, 0x24);
    if (data_02130174.fc == 0 || data_02130174.f14 == 0 || data_02130174.f14 == 6) {
        return 0;
    }
    if (data_02130510.f1b0 != 1) {
        return 0;
    }
    if (data_02130510.f6d6 != 0) {
        return 0;
    }
    n = 0;
    if (a != 0) {
        n = func_02061414(a, 0);
        if (n == -1) n = 0;
    }
    func_02061300(buf, n - 4, 9);
    data_02130510.f6c0 = n + 1;
    i = 0;
    goto c1;
b1:
    if (func_020a5e30(data_02130510.s[i].f0, buf, 9) == 0) {
        func_020a5e60(data_02130510.s[i].f0);
    }
    i++;
c1:
    if (i < 9) goto b1;
    func_020a5dec(buf);
    i = 0;
    goto c2;
b2:
    {
        Slot *p = &data_02130510.s[i];
        s16 v;
        p->f0 = buf[i];
        p->fl = (func_020b4e18(buf[i], 8) & 1) != 0;
        v = data_0211d2bc[i];
        p->f4 = v;
        p->fa = v;
        p->fc = func_02002c84(v - p->f4, 10);
        func_020a6c08(p->f10, p->f0);
    }
    i++;
c2:
    if (i < 9) goto b2;
    func_020ac4c8(1);
    return 1;
}
