#include "types.h"

typedef struct Q {
    u8 pad[0x12];
    u16 f12;
} Q;


typedef struct X {
    void *f0;
    struct P *f4;
    u8 pad[4];
    s32 fc;
    s32 f10;
} X;

typedef struct S {
    u8 pad[8];
    X *f8;
    void (*fc)(s32);
} S;

typedef struct Tk {
    u8 pad[8];
    X *f8;
} Tk;

typedef struct P {
    u8 pad[0x4c];
    s32 f4c;
    s32 f50;
    u8 pad2[0xc4 - 0x54];
    Q *fc4;
    u8 pad3[0xda - 0xc8];
    u16 fda;
    u8 pad4[0xf4 - 0xdc];
    u8 ff4;
} P;

extern Tk *func_0201db30(s32, void *, s32, s32);
extern void func_0205bc68(void);
extern u16 func_02049d5c(void);
extern s32 func_02011d18(s32);
extern void *func_020415ec(void *, void *);
extern void func_0201f188(void *);

void func_0205bedc(S *self)
{
    X *x = self->f8;
    s32 v = 0x1000;
    s32 i;
    s32 s;
    if ((x->f4->fda & 0x100) == 0) {
        Tk *t;
        x->f4->ff4 |= 0x10;
        t = func_0201db30(5, func_0205bc68, v, 0xa9);
        t->f8 = self->f8;
        i = 0;
        goto c1;
    b1:
        v += (0x800 - v) / 32;
        x->f4->f4c = 0x1000;
        s = func_02049d5c();
        x->f4->f50 = v + s % func_02011d18(0x800 - v);
        self->fc(1);
        i++;
    c1:
        if (i < 0x10) goto b1;
    b2:
        v += (0x400 - v) / 32;
        x->f4->f4c = 0x1000;
        s = func_02049d5c();
        x->f4->f50 = v + s % func_02011d18(0x400 - v);
        if (x->fc == 0) {
            self->fc(1);
            goto b2;
        }
    b3:
        v += (0x1000 - v) / 6;
        if (v < 0xf33) {
            x->f4->f4c = 0x1000;
            x->f4->f50 = v;
            self->fc(1);
            goto b3;
        }
        x->f4->f4c = 0x1000;
        x->f4->f50 = 0x1000;
    w4:
        if (x->f10 == 0) {
            self->fc(1);
            goto w4;
        }
        x->f4->ff4 &= ~0x10;
    }
    x->f4->fc4->f12 = 0;
    x->f4->fc4 = func_020415ec(x->f4->fc4, x->f4->fc4);
    func_0201f188(x);
}
