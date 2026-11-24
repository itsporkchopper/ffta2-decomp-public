#include "types.h"

typedef struct { u8 pad[0xc4]; s32 pp : 4; s32 f : 1; } P;

extern u8 *func_020b1084(u8 *, u32, u32, u8 *);
extern u8 *func_020b1888(u8 *, u32);
extern void func_020b3790(u8 *, u32);
extern void func_020b48f4(u8 *, s32);
extern void func_020b278c(u8 *, s32, s32, s32, s32);
extern void func_020b4c24(u8 *, u8 *, s32, s32);
extern s32 func_0201ead8(void);
extern s32 func_0201eae8(void);
extern s32 func_0201eac8(void);
extern s32 func_020ca450(void);
extern void func_020b472c(u8 *, s32, s32, s32, s32);
extern void func_020ca9bc(u8 *);
extern void func_020caa18(u8 *);
extern s32 Stub_ReturnZero(u8 *, s32);

s32 func_ov012_02133f0c(u8 *self, u32 *msg) {
    switch (msg[0]) {
    case 1: {
        u32 *s = (u32 *)msg[2];
        u32 id = msg[1];
        u32 k;
        u8 *x;
        u8 *o;
        *(u32 *)(self + 0x80) = s[5];
        k = s[0];
        x = self ? func_020b1084(self + 0x24, id, k, self) : 0;
        o = func_020b1888(self + 0x24, s[3]);
        *(u32 *)(self + 0x7c) = *(u32 *)(o + 0x14);
        if (s[4] != 0) func_020b3790(*(u8 **)(self + 0x7c), s[4]);
        func_020b48f4(*(u8 **)(self + 0x7c), 0);
        if (*(u8 **)(self + 0x7c) != 0) *(s8 *)(*(u8 **)(self + 0x7c) + 0xb8) = -1;
        if (*(u8 **)(self + 0x7c) != 0) *(s8 *)(*(u8 **)(self + 0x7c) + 0xba) = -1;
        func_020b278c(self, *(s16 *)(x + 4), *(s16 *)(x + 6), *(u16 *)(x + 8), *(u16 *)(x + 0xa));
        func_020b4c24(*(u8 **)(self + 0x7c), self + 0x84, 0, 0);
        break;
    }
    case 12: {
        u8 *p = *(u8 **)(self + 0x7c);
        s32 a = func_0201ead8();
        s32 b = func_0201eae8();
        s32 c = func_0201eac8();
        func_020b472c(p, a, b, c, func_020ca450());
        break;
    }
    case 5:
        func_020ca9bc(self + 0x84);
        break;
    case 4:
        func_020caa18(self + 0x84);
        break;
    case 8: {
        u8 *p = *(u8 **)(self + 0x7c);
        s32 fl;
        s32 v;
        if (p != 0) fl = ((P *)p)->f != 0;
        else fl = 0;
        v = *(s32 *)(*(u8 **)(self + 0x80) + 0x30);
        if (v != fl) func_020b48f4(p, v);
        break;
    }
    case 13:
        switch (msg[1]) {
        case 0x8000:
            break;
        case 0x8001: {
            u8 *d = *(u8 **)(self + 0x80);
            (d + d[0x26])[0x22] = msg[2];
            func_020b48f4(*(u8 **)(self + 0x7c), 0);
            *(s32 *)(*(u8 **)(self + 0x80) + 0x30) = 0;
            *(s32 *)(*(u8 **)(self + 0x80) + 0x34) = 1;
            break;
        }
        case 0x8002:
            break;
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
