#include "types.h"

typedef struct {
    u8 pad0[0xa];
    s16 ha;
    u8 padc[2];
    s16 he;
} S;

typedef struct {
    S *s0;
    u8 pad4[0x8 - 0x4];
    u32 w8;
    u8 padc[2];
    u16 he;
    u8 pad10[2];
    u16 h12;
} P;

typedef struct {
    u8 pad0[0x8c];
    u16 h8c;
    u8 pad8e[0x94 - 0x8e];
} E;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pada0[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} O;

typedef struct {
    u8 pad0[0x5ec];
    u16 hec;
} Q;

typedef struct {
    u8 pad0[0xa];
    u16 ha;
} P80;

typedef struct {
    u8 pad0[0x22];
    u16 h22;
    u8 pad24[0x7c - 0x24];
    O *o;
    P80 *p80;
    Q *q;
    u8 pad88[0x204 - 0x88];
    s32 w204;
    u8 pad208[0x214 - 0x208];
    s32 w214;
    E *e218;
} Self;

extern s32 func_0208ac10(void);
extern void func_0210a9e0(s32, s32);
extern void func_020e6328(s32);
extern void func_020e0efc(s32, s32, s32);
extern void func_ov011_02134aec(Self *);
extern void func_ov011_02134b1c(Self *, s32, s32);
extern s32 func_ov011_021346bc(Self *, s32);
extern P *func_020b1888(void *, s32);
extern void func_020b3990(void *, s32);
extern s32 func_ov011_02134e98(Self *);
extern void func_020b3be0(void *, s32, s32, s32);
extern s32 func_021121d0(void);
extern void func_021122fc(u16);
extern void func_021115c8(u16);

#pragma opt_lifetimes off
s32 func_ov011_02135348(Self *self) {
    P *arr[6];
    s32 j;
    P **pp;
    s32 t;
    E *e;
    s32 r;
    if (func_0208ac10() == 5) {
        func_0210a9e0(0, -0xe);
        func_020e6328(0);
        func_020e0efc(0, 0, -0x20);
    }
    func_ov011_02134aec(self);
    func_ov011_02134b1c(self, 3, 0x23c0);
    func_ov011_02134b1c(self, 0x14, 0x23c0);
    func_ov011_021346bc(self, 0x378);
    if (func_0208ac10() == 3 || func_0208ac10() == 6) {
        P *p = func_020b1888((u8 *)self + 0x24, 0xe);
        p->w8 |= 0x40000000;
    }
    arr[0] = func_020b1888((u8 *)self + 0x24, 4);
    arr[1] = func_020b1888((u8 *)self + 0x24, 5);
    arr[2] = func_020b1888((u8 *)self + 0x24, 6);
    arr[3] = func_020b1888((u8 *)self + 0x24, 7);
    arr[4] = func_020b1888((u8 *)self + 0x24, 8);
    arr[5] = func_020b1888((u8 *)self + 0x24, 9);
    pp = arr;
    if (self->q->hec == 0x14 || self->q->hec == 3) {
        j = 0;
        goto c1;
    b1:
        {
            P *p = pp[j];
            j++;
            p->h12 = p->s0->he + 0x13;
        }
    c1:
        if (j < 3) goto b1;
        j = 0;
        pp = arr + 3;
        goto c2;
    b2:
        {
            P *p = pp[j];
            j++;
            p->he = p->s0->ha + 0x13;
        }
    c2:
        if (j < 3) goto b2;
        self->h22 = self->p80->ha + 0x13;
        func_020b3990(self->o, 6);
    } else {
        j = 0;
        goto c3;
    b3:
        {
            P *p = pp[j];
            j++;
            p->h12 = p->s0->he;
        }
    c3:
        if (j < 3) goto b3;
        j = 0;
        pp = arr + 3;
        goto c4;
    b4:
        {
            P *p = pp[j];
            j++;
            p->he = p->s0->ha;
        }
    c4:
        if (j < 3) goto b4;
        self->h22 = self->p80->ha;
        func_020b3990(self->o, 5);
    }
    func_ov011_02134e98(self);
    if (self->w204 < 0) {
        self->w204 = 0;
    }
    self->w214 = self->w204;
    func_020b3be0(self->o, 0, self->w214, 0);
    {
        O *o = self->o;
        if (o == 0) {
            t = 0;
        } else {
            t = o->ha8 + o->ha2 + o->h9e * (o->ha6 + o->ha4);
        }
    }
    e = &self->e218[t];
    r = func_021121d0();
    if (r != 2) {
        func_021122fc(e->h8c);
    } else if (r == 2) {
        func_021115c8(e->h8c);
    }
    return 0;
}
