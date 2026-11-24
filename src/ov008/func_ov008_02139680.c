#include "types.h"

typedef struct {
    u8 pad[0xc4];
    u32 flags;
} X;

typedef struct {
    u8 pad[0x7c];
    X *f7c;
    u8 *f80;
    u8 pad2[0x8c - 0x84];
    u8 f8c[0x1d2 - 0x8c];
    u16 f1d2;
    u8 pad3[2];
    s8 f1d6;
    u8 f1d7;
} O;

typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
} M;

extern void func_ov008_02139128(O *o);
extern void func_ov008_02139208(O *o);
extern u32 func_ov008_02139618(O *o, M *m);
extern void func_020ca9bc();
extern void func_020caa18();
extern void func_020b48f4();
extern s32 func_020e1190();
extern s32 func_020e115c();
extern void func_020e10c8();
extern void func_020e0b90();
extern void func_0201f188();
extern s32 func_0201ead8();
extern s32 func_0201eae8();
extern s32 func_0201eac8();
extern s32 func_020ca450();
extern s32 func_020e0cc0();
extern s32 func_020b472c();
extern void func_020a2ae8();
extern void func_020b3630();
extern void func_020b26d8();
extern u32 Stub_ReturnZero();

u32 func_ov008_02139680(O *o, M *m)
{
    switch (m->f0) {
    case 1:
        func_ov008_02139128(o);
        o->f1d2 = m->f0;
        break;
    case 3:
        func_ov008_02139208(o);
        o->f1d2 = m->f0;
        break;
    case 5:
        func_020ca9bc(o->f8c);
        func_020b48f4(o->f7c, 1);
        o->f1d2 = m->f0;
        break;
    case 4:
        func_020caa18(o->f8c);
        if (func_020e1190() != 0) {
            func_020e10c8();
            o->f1d6 = 6;
        }
        func_020b48f4(o->f7c, 0);
        func_020e0b90(0x48);
        o->f1d2 = m->f0;
        break;
    case 6:
        if (o->f80 != 0) {
            func_0201f188(o->f80);
            o->f80 = 0;
        }
        o->f1d2 = m->f0;
        break;
    case 12: {
        s32 a = func_0201ead8();
        s32 b = func_0201eae8();
        s32 c = func_0201eac8();
        s32 d = func_020ca450();
        if (d & 2) {
            if (func_020e0cc0(0x48) == 3) {
                a = 0x800;
            } else if (func_020e0cc0(0x49) == 3) {
                a = 0x100;
            }
        }
        if (func_020b472c(o->f7c, a, b, c, d) == 0) {
            if (a & 0x800) {
                func_020a2ae8(8);
                func_020b3630(o->f7c, 0x8003);
                if (o->f7c != 0) o->f7c->flags &= ~0x20;
            } else if (a & 0x100) {
                func_020a2ae8(8);
                func_020b3630(o->f7c, 0x8002);
            }
        }
        break;
    }
    case 8:
        if (o->f1d6 != 0) {
            if (func_020e1190() != 0 || func_020e115c() != 0) {
                o->f1d6 = 0;
            }
        }
        if (o->f1d6 == 0) {
            if (o->f7c != 0) o->f7c->flags |= 0x20;
        }
        if (o->f1d7 == 0) {
            if (o->f7c != 0) o->f7c->flags &= ~0x20;
        }
        break;
    case 13:
        switch (m->f4 - 0x8000) {
        case 0:
        case 3:
            o->f1d6 = func_ov008_02139618(o, m);
            break;
        case 1:
            return 1;
        case 2:
            func_020b26d8();
            break;
        }
        break;
    case 2:
        o->f1d2 = m->f0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
