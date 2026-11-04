#include "types.h"

typedef struct { u16 f0; u16 pad2; u16 f4; u16 pad6; u16 f8; u16 fa; s32 fc; s32 f10; s32 f14; s32 f18; s32 f1c; } G;
typedef struct { s32 f0; } H;
typedef struct { u8 p[4]; s32 f4; } Q;
typedef struct { u8 p[0xc]; void (*cb)(s32); } Self;

/* Declared as its first 8 bytes; the later fields go through the full
   layout G. Accesses past the declared size alias every global, which
   keeps the ROM's store order against data_ov013_0213d16c/d14c/d168. */
typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; } G8;
extern G8 data_ov013_021381e0;
#define GF (*(G *)&data_ov013_021381e0)
extern s32 data_ov013_0213d16c;
extern s32 data_ov013_0213d14c;
extern s32 data_ov013_0213d168;
extern u8 data_ov013_0213d1a0[];
extern u8 data_ov013_0213d1e0[];
extern s32 data_ov013_0213c20c[];
extern H data_ov013_0213d170;
extern s8 data_ov013_0213d18d;
extern s8 data_ov013_0213d18c;
extern s8 data_ov013_0213d18e;
extern s8 data_ov013_0213d18f;
extern s8 data_02129a6b;
extern s8 data_ov013_02138201;
extern s8 data_ov013_02138200;
extern Q *data_ov013_0213d190;

extern u16 func_ov013_02136b54(void);
extern void func_ov013_021359d4(void);
extern void func_ov013_02136734(void *f);
extern void func_ov013_0213563c(s32 a);
extern void func_0201ddf0(void *self, void *f);
extern void func_0201ddf8(void *self, void *f);
extern void func_02009594(void *p, s32 v, s32 n);
extern s32 func_ov013_02134024(void *self, s32 id);
extern void func_020e0ac0(s32 a, s32 b, s32 c, s32 d);
extern void func_02057458(s32 a);
extern s32 func_ov013_02135668(void);
extern void func_ov013_02135cc0(void);
extern void func_ov013_02132fdc(s32 a);
extern s32 func_0201ead8(void);
extern s32 func_020ca450(void);
extern s32 func_020e0cc0(s32 a);
extern void func_020e0bfc(s32 a, s32 b);
extern s32 func_020574cc(void);
extern void func_020539bc(s32 a, s32 b);
extern void func_020b274c(s32 a, s32 b);
extern s32 func_ov013_0213320c(s32 a);
extern s32 func_ov013_02133340(s32 a);
extern void func_ov013_021333c4(void);
extern s32 func_ov013_021333f0(s32 a);
extern s32 func_ov013_021334c4(void);
extern s32 func_ov013_02133584(s32 a, s32 b);
extern s32 func_ov013_021338fc(s32 a, s32 b);
extern s32 func_ov013_02135678(void);
extern void func_ov013_02135ca4(void);
extern void func_ov013_021350f8(void);
extern void func_ov013_02135d7c(void);
extern void func_02057478(s32 a);
extern void func_020e0b90(s32 a);
extern void func_0201e80c(void *self, void *p, s32 c);
extern void func_ov013_02132fc0(void);
extern void func_ov013_02133f30(void);
extern void func_ov013_02133fa0(void);

void func_ov013_02134100(Self *self)
{
    s32 h;
    s32 r7;
    s32 r8;
    s32 i;

    GF.fa = func_ov013_02136b54();
    GF.f18 = 0;
    data_ov013_021381e0.f0 = 0;
    GF.f8 = 0;
    data_ov013_0213d16c = -1;
    data_ov013_0213d14c = 0;
    GF.f1c = 0;
    GF.fc = 0;
    GF.f10 = 0;
    data_ov013_021381e0.f4 = 0;
    data_ov013_0213d168 = 1;
    func_ov013_021359d4();
    func_ov013_02136734(func_ov013_02132fc0);
    func_ov013_0213563c(0x400563);
    func_0201ddf0(self, func_ov013_02133f30);
    func_0201ddf8(self, func_ov013_02133fa0);
    func_02009594(data_ov013_0213d1a0, 0, 0x40);
    func_02009594(data_ov013_0213d1e0, 0, 0x20);
    i = 0;
    goto c0;
b0:
    data_ov013_0213c20c[i] = 0;
    i++;
c0:
    if (i < 0x10) goto b0;
    data_ov013_0213d170.f0 = 0;
    h = func_ov013_02134024(self, 0xcb99);
    func_020e0ac0(0, 1, 0x23de, 0);
    func_02057458(1);
    self->cb(1);
    data_ov013_0213d18d = 0;
    data_ov013_0213d18c = 0;
    r7 = 1;
    for (;;) {
        if (func_ov013_02135668() == 8) {
            func_ov013_02135cc0();
            r7 = 0;
            func_ov013_02132fdc(r7);
            self->cb(1);
            goto next;
        }
        if (data_ov013_0213d18d == 0) {
            r8 = func_0201ead8();
            if (func_020ca450() & 2) {
                if (func_020e0cc0(1) == 3) r8 = 2;
            }
            if (r8 & 2) {
                func_020e0bfc(1, 0);
                data_02129a6b = 2;
            }
        }
        if (func_020574cc() == 1) {
            func_020e0bfc(1, 0);
            data_02129a6b = 2;
        }
        if (data_02129a6b == 2) {
            if (data_ov013_0213d18e != 6 && data_ov013_0213d18e != 5 && data_ov013_0213d18e != 4) {
                func_020e0bfc(1, 0);
                data_ov013_0213d18e = 2;
            }
            break;
        } else if (data_ov013_0213d18c == 0 && GF.f8 >= 0x960) {
            data_ov013_0213d18e = 3;
            func_020e0bfc(1, 0);
            break;
        }
        data_ov013_02138200++;
        if (data_ov013_02138200 >= 0x2d) {
            data_ov013_02138201 = (data_ov013_02138201 + 1) & 1;
            data_ov013_02138200 = 0;
        }
        func_020539bc(h, (u8)data_ov013_02138201);
        if (func_ov013_02135668() == 3) {
            self->cb(1);
            goto next;
        }
        if (data_ov013_0213d168 == 1 && GF.f1c != 3) {
            self->cb(1);
            goto next;
        }
        switch (GF.f1c) {
        case 0:
            func_020b274c(data_ov013_0213d190->f4, 1);
            func_ov013_0213320c(r7);
            break;
        case 1:
            r7 = func_ov013_02133340(GF.f14);
            break;
        case 2:
            func_ov013_021333c4();
            break;
        case 3:
            r7 = func_ov013_021333f0(GF.f14);
            break;
        case 4:
            if (func_ov013_021334c4() != 0) data_02129a6b = 2;
            r7 = (r7 + 1) & 1;
            break;
        case 5:
            r7 = func_ov013_02133584(0xb4, 0xf0);
            if (data_ov013_0213d18e != 1) goto join;
            goto done;
        case 6:
            r7 = func_ov013_021338fc(0x78, 0xf0);
            if (data_ov013_0213d18e == 1) goto done;
            break;
        }
    join:
        self->cb(1);
    next:
        data_ov013_021381e0.f0++;
    }
done:
    if (func_ov013_02135678() == 0x14 || func_ov013_02135678() == 0xc) {
        data_ov013_0213d18e = 5;
    }
    if (func_ov013_02135668() == 9 || func_ov013_02135668() == 10) {
        func_ov013_02135ca4();
        for (;;) { if (func_ov013_02135668() == 1) break; self->cb(1); }
    }
    func_0201ddf0(self, 0);
    func_0201ddf8(self, 0);
    if (func_ov013_02135668() == 2) func_ov013_021350f8();
    func_ov013_02135cc0();
    for (;;) { if (func_ov013_02135668() == 1) break; self->cb(1); }
    func_ov013_02135d7c();
    if (func_020574cc() != 0) {
        data_ov013_0213d18e = 6;
        func_02057478(2);
        self->cb(1);
        func_02057478(0);
    }
    func_02057458(0);
    func_020b274c(data_ov013_0213d190->f4, 0);
    func_020e0b90(1);
    func_0201e80c(self, &h, 0);
    data_ov013_0213d18f = 1;
    for (;;) self->cb(1);
}
