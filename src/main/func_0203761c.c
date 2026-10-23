#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off

typedef struct {
    u8 b0, b1;
    u16 w2;
    u32 f4, f8;
    u8 pad[0x30 - 0xc];
    u8 b30;
} E;

typedef struct {
    u8 pad0[8];
    u8 b8;
    u8 pad1[0x10 - 9];
    u8 b10[8];
    u8 pad2[0x1d0 - 0x18];
    u32 p1d0;
    u8 pad3[0x1ec - 0x1d4];
    u8 b1ec;
    u8 pad4[2];
    u8 b1ef;
    u8 pad5;
    u8 b1f1;
    u16 w1f2;
    u8 pad6[0x204 - 0x1f4];
    void (*fn204)(u32, u32, u32, u32);
    u32 p208;
    void (*fn20c)(u32, u32, u32, u32);
    u32 p210;
} A;

typedef struct { u8 pad[0xc]; s8 cur; } B;

extern A *data_021289dc;
extern B *data_02128f44;
extern u32 data_02128f3c;
extern u32 data_021289d8;
extern u32 data_02128f1c, data_02128f34, data_02128b64, data_02128b84, data_02128b74;
extern u32 data_02128b60, data_02128f30, data_02128b80;
extern struct { u32 a; u8 b; } data_02128f24;
extern u8 data_02128308[];
extern u32 data_0212876c;

extern void func_0202fda8(s32);
extern void func_02029384(s32);
extern void func_02027a78(A *);
extern void func_020b58a8(u32);
extern void func_02091738(void);
extern void func_0203869c(u32, E *, s32, s32, s32);
extern void func_02039f58(u32, u32);
extern void func_020908a8(void);
extern void func_0209083c(void);
extern u32 func_02021668(u32, u32, u32, u32);
extern void func_020218a4(u32, u32);
extern s32 func_02026ed0(void);
extern void func_02026ec0(s32);
extern void func_0203a008(u32, u32, u32);
extern void func_02088108(u32, u32);
extern void func_020880d8(u32, u32);
extern void func_02028198(void *, void *, s32);

s32 func_0203761c(u8 *self, s32 a1, s32 a2, s32 a3) {
    s32 fx;
    s32 i;
    if (self[0x10] == 0) return 1;
    fx = a3 >> 12;
    for (i = 0; i < self[0x10]; i++) {
        E *e = (E *)(self + 0x14 + i * 0x34);
        if (e->w2 > fx) break;
        if (e->w2 < fx - 1) continue;
        if (e->b30 == 1) {
            if (data_02128f44->cur != data_021289dc->b1ef - 1) continue;
        }
        switch (e->b0) {
        case 0x2a:
            func_0202fda8(-1);
            func_02029384(a1);
            break;
        case 3: {
            B *b = data_02128f44;
            A *a;
            s32 k = b->cur;
            s32 n;
            if (k == -1) k = 0;
            a = data_021289dc;
            n = a->b1ef;
            if (k >= n) break;
            if ((((u32 *)a)[0x228 / 4] >> 8 & 1) == 1) break;
            if ((a->w1f2 >> 9 & 1) == 0) {
                u32 x = a->b10[k];
                u32 sc = data_02128f3c;
                u32 sd = data_021289d8;
                if (a->fn204 != 0) {
                    if (n == 1 || k == n - 1) {
                        a->fn204(a->p208, x, 0, n - 1);
                    } else if (data_02128f24.a != 0) {
                        data_02128f24.a = 0;
                        a->fn204(a->p208, a->b10[0], data_02128f24.b, 0);
                    } else {
                        a->fn204(a->p208, x, a->b10[k + 1], 0);
                    }
                }
                data_021289dc = a;
                data_021289d8 = a->p1d0;
                data_02128f1c = a->p1d0 + 0x10;
                data_02128f34 = a->p1d0 + 0x1c;
                data_02128b64 = a->p1d0 + 0x220;
                data_02128b84 = a->p1d0 + 0x224;
                data_02128b74 = a->p1d0 + 0x228;
                data_02128b60 = (u32)a + 0x38;
                data_02128f30 = (u32)a + 0x40;
                data_02128b80 = (u32)a + 0x88;
                func_02027a78(a);
                data_02128f44 = b;
                data_02128f3c = sc;
                data_021289d8 = sd;
                data_021289dc->b1f1++;
                func_020b58a8(x);
                func_02091738();
            } else {
                if (((data_0212876c >> 0) & 0x10) != 0) a->p210 |= 1 << k;
                data_021289dc->b1f1++;
            }
            break;
        }
        case 4: {
            B *b = data_02128f44;
            A *a;
            s32 k = b->cur;
            if (k == -1) k = 0;
            a = data_021289dc;
            if ((a->w1f2 >> 9 & 1) == 0) {
                u32 x = a->b8;
                u32 sc = data_02128f3c;
                u32 sd = data_021289d8;
                if (a->fn20c != 0) a->fn20c(a->p210, x, 0, 0);
                data_021289dc = a;
                data_021289d8 = a->p1d0;
                data_02128f1c = a->p1d0 + 0x10;
                data_02128f34 = a->p1d0 + 0x1c;
                data_02128b64 = a->p1d0 + 0x220;
                data_02128b84 = a->p1d0 + 0x224;
                data_02128b74 = a->p1d0 + 0x228;
                data_02128b60 = (u32)a + 0x38;
                data_02128f30 = (u32)a + 0x40;
                data_02128b80 = (u32)a + 0x88;
                func_02027a78(a);
                data_02128f44 = b;
                data_02128f3c = sc;
                data_021289dc->b1f1++;
                func_020b58a8(x);
                func_02091738();
            } else {
                if (((data_0212876c >> 0) & 0x10) != 0) a->p210 |= 1 << k;
                data_021289dc->b1f1++;
            }
            break;
        }
        case 5:
        case 0x27:
            func_0203869c(0, e, a1, a2, a3);
            break;
        case 6: {
            s32 x, y, z, w;
            for (x = 0; x < 0x80; x++) {
                u8 *p = (u8 *)((u32 *)data_02128f34)[x + 1];
                if (p == 0) continue;
                for (y = 0; y < 0x10; y++) {
                    u8 *q = (u8 *)((u32 *)p)[y + 0xb];
                    if (q == 0) continue;
                    for (z = 0; z < q[3]; z++) {
                        u8 *r = (u8 *)((u32 *)q)[z + 5];
                        if (r == 0 || r[1] != 2) continue;
                        for (w = 0; w < r[0x10]; w++) {
                            u8 *s = r + 0x14 + w * 0x34;
                            if (s[0] == 5 && *(u32 *)(s + 0x2c) != 0 && s[0x2a] != 0) {
                                func_02028198(s + 0x2c, s + 0x12, 1);
                            }
                        }
                    }
                }
            }
            break;
        }
        case 8:
            func_02039f58(data_02128f3c, (u32)data_02128f44);
            func_02029384(a1);
            data_021289dc->b1ec &= ~4;
            break;
        case 10:
            func_020908a8();
            break;
        case 11:
            func_0209083c();
            break;
        case 13: {
            u32 r = func_02021668(data_021289dc->b8, (u32)data_021289dc + 0x10, data_021289dc->b1ef, e->f4);
            func_020218a4(r, e->f8);
            break;
        }
        case 22:
            if (func_02026ed0() == 1) func_02026ec0(2);
            if (data_02128308[0] == 0 && (s8)data_02128308[0x34] == 1) data_02128308[0] = 2;
            break;
        case 0x29:
            func_0203a008(data_02128f3c, (u32)data_02128f44, e->f4);
            break;
        case 28:
            func_02088108(3, (u16)e->f4);
            break;
        case 29:
            func_020880d8(3, (u16)e->f4);
            break;
        default:
            break;
        }
    }
    return 1;
}
