#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

typedef struct {
    u32 w[9];
} D;

typedef struct {
    u32 flag;
    D d;
} Ent;

typedef struct {
    u8 pad[0x1c];
    u32 w1c;
    u32 w20;
    u8 pad24[0x1ec - 0x24];
    Ent ent[3];
} G;

typedef struct {
    u8 pad0[0xa];
    s8 b0a;
    u8 pad0b[0x2c - 0xb];
    struct { u8 pad[8]; D d; } s[4];
} E;

extern G *data_ov009_02134e6c;
extern u8 data_ov009_02134e62[];

extern s32 func_0210d52c(C *c, void *buf, void *p);
extern s32 func_0210d550(void *buf);
extern s32 func_0210d59c(void *e, s32 *out);
extern s32 func_0210d674(void *e, s32 a);
extern void func_0210cef4(s32 a);
extern s32 func_0210cee4(void);
extern void func_02009594(void *p, s32 v, s32 n);

#pragma opt_strength_reduction off
void func_ov009_02134a5c(C *self, s32 *out)
{
    u8 *buf;
    E *e;
    s32 a;
    s32 b;
    s32 i;
    s32 local;
    s32 zero;

    buf = (u8 *)data_ov009_02134e6c + 0x34;
    *out = i = 0;
    zero = 0;
    for (i = 0; i < 3; i++) {
        data_ov009_02134e6c->ent[i].flag = zero;
    }
    if (func_0210d52c(self, buf, data_ov009_02134e62) == 1) {
        data_ov009_02134e6c->w20 = 0;
        data_ov009_02134e6c->w1c = 1;
        *out = 4;
        return;
    }
    e = (E *)(buf + func_0210d550(buf) * 0xdc);
    if (func_0210d59c(e, &local) == 0) {
        if (local == 3) {
            *out = 3;
        }
        func_0210cef4(0);
        data_ov009_02134e6c->w20 = 0;
        data_ov009_02134e6c->w1c = 1;
        return;
    }
    a = func_0210d674(e, 0);
    b = func_0210d674(e, 1);
    if (a < 0) {
        data_ov009_02134e6c->ent[0].flag = 0;
        func_02009594(&data_ov009_02134e6c->ent[0].d, 0, 0x24);
    } else {
        data_ov009_02134e6c->ent[0].flag = 1;
        data_ov009_02134e6c->ent[0].d = e->s[a].d;
        ((u8 *)data_ov009_02134e6c)[0x201] = 0;
    }
    if (b < 0) {
        data_ov009_02134e6c->ent[1].flag = 0;
        func_02009594(&data_ov009_02134e6c->ent[1].d, 0, 0x24);
    } else {
        data_ov009_02134e6c->ent[1].flag = 1;
        data_ov009_02134e6c->ent[1].d = e->s[b].d;
        ((u8 *)data_ov009_02134e6c)[0x229] = 0;
    }
    if (func_0210cee4() < 0) {
        s32 v = e->b0a;
        if (v >= 2) v = 0;
        if (v == 0) {
            if (a < 0) v = 1;
        }
        if (v == 1) {
            if (b < 0) v = 0;
        }
        func_0210cef4(v);
    }
    data_ov009_02134e6c->w1c = 1;
    data_ov009_02134e6c->w20 = func_0210cee4();
}
