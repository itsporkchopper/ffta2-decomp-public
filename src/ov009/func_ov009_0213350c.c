#include "types.h"

typedef struct A {
    u8 pad[0x24];
    u8 o24[0x58];
    struct A *p7c;
    u8 o80[4];
} A;

typedef struct {
    u32 pad[5];
    A *w14;
} W;

typedef struct {
    u32 w0;
} G;

extern G *data_ov009_02134e6c;
extern void *func_020b1084(void *p, u32 a, u32 b, void *o);
extern W *func_020b1888(void *p, u32 i);
extern void func_020b4c24(void *a, void *b, u32 c, u32 d);
extern u32 func_0210ced4(void);
extern void func_ov009_02133478(void *a);
extern void func_020b020c(void *w, u16 s, u32 z);
extern void func_020b3790(void *p, void *f);
extern void func_020b25c8(void *p);
extern void func_020e0efc(u32 a, u32 b, u32 c);
extern void func_020e0ac0(u32 a, u32 b, u32 c, u32 d);
extern void func_020ca9bc(void *p);
extern void func_020caa18(void *p);
extern void func_020e0b90(u32 v);
extern void func_020b1834(void *p);
extern void func_ov009_02132fc0(void);

u32 func_ov009_0213350c(A *a, u32 *b)
{
    u32 v;
    W *w;
    u32 s;

    switch (*b) {
    case 1:
        v = data_ov009_02134e6c->w0;
        if (a != 0) {
            func_020b1084(a->o24, v, 0, a);
        }
        w = func_020b1888(a->o24, 0x10);
        a->p7c = w->w14;
        func_020b4c24(a->p7c, a->o80, 0x38, 0);
        w = func_020b1888(a->o24, 0xe);
        switch (func_0210ced4()) {
        case 0:
        case 3:
            s = 0xcb8d;
            func_ov009_02133478(func_020b1888(a->o24, 0));
            break;
        case 1:
        case 2:
            s = 0xcb8e;
            break;
        }
        func_020b020c(w, s, 0);
        func_020b3790(a->p7c, func_ov009_02132fc0);
        func_020b25c8(a);
        func_020e0efc(2, 0, 0xad);
        func_020e0ac0(0, 1, 0x23de, 0);
        break;
    case 5:
        func_020ca9bc(a->o80);
        break;
    case 4:
        func_020caa18(a->o80);
        func_020e0b90(1);
        break;
    case 8:
        if (a->p7c != 0 && a->p7c->p7c != 0) {
            func_020b1834(a->p7c->p7c->o24);
        }
        break;
    }
    return 0;
}
