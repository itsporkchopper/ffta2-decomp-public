#include "types.h"

typedef struct {
    u8 pad0[0x5ec];
    u16 hec;
    u8 pad5ee[0x5f4 - 0x5ee];
    s32 w5f4;
    s32 w5f8;
    u8 pad5fc[0x600 - 0x5fc];
    u16 h600;
} Q;

typedef struct {
    u8 pad0[0x8c];
    u16 h8c;
    u16 h8e;
    u8 pad90[0x94 - 0x90];
} E;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    s16 ha0;
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} O;

typedef struct {
    u8 pad0[0x7c];
    O *o;
    u8 pad80[0x84 - 0x80];
    Q *q;
    u8 pad88[0x212 - 0x88];
    u16 h212;
    u8 pad214[0x218 - 0x214];
    E *e218;
    u32 fl;
} Self;

extern void *func_ov011_021345dc(Self *);
extern u32 func_020b4e18(void *, s32);
extern s32 func_020d0bf8(s32);
extern void func_020d0c20(s32, s32);
extern void func_ov011_02134e10(Self *);
extern void func_ov011_02134638(Self *);
extern void func_020e02b8(s32);

s32 func_ov011_02136088(Self *self) {
    E *e;
    s32 t;
    if (self->o == 0) {
        t = 0;
    } else {
        t = self->o->ha8 + self->o->ha2 + self->o->h9e * (self->o->ha6 + self->o->ha4);
    }
    e = &self->e218[t];
    if (self->o == 0) {
        t = 0;
    } else {
        t = self->o->ha8 + self->o->ha2 + self->o->h9e * (self->o->ha6 + self->o->ha4);
    }
    self->q->w5f4 = t;
    if (self->q->hec == 5) {
        switch (e->h8e) {
        case 0x61:
            self->q->w5f8 = func_020b4e18(func_ov011_021345dc(self), 0xb);
            self->q->h600 = 0x11;
            self->fl &= ~0x200;
            self->fl &= ~0x400;
            if (func_020d0bf8(0x47) == 0) {
                func_020d0c20(0x47, 1);
                self->h212 = 0xcb80;
                func_ov011_02134e10(self);
                return 0;
            }
            func_ov011_02134638(self);
            func_020e02b8(0);
            return 0;
        case 0x63:
            self->q->w5f8 = e->h8e;
            self->q->h600 = 0x10;
            self->fl &= ~0x400;
            if (func_020d0bf8(0x48) == 0) {
                func_020d0c20(0x48, 1);
                self->h212 = 0xcb81;
                func_ov011_02134e10(self);
                return 0;
            }
            func_ov011_02134638(self);
            func_020e02b8(0);
            return 0;
        case 0x64:
            self->q->w5f8 = e->h8e;
            self->q->h600 = 0x10;
            self->fl &= ~0x400;
            if (func_020d0bf8(0x49) == 0) {
                func_020d0c20(0x49, 1);
                self->h212 = 0xcb82;
                func_ov011_02134e10(self);
                return 0;
            }
            func_ov011_02134638(self);
            func_020e02b8(0);
            return 0;
        default:
            return 1;
        }
    }
    if (e->h8c == 0) {
        if (e->h8e != 0x63 && e->h8e != 0x64) {
            goto ret1;
        }
    }
    self->q->w5f8 = e->h8e;
    self->q->h600 = 0xf;
    self->fl &= ~0x400;
    func_ov011_02134638(self);
    func_020e02b8(0);
    return 0;
ret1:
    return 1;
}
