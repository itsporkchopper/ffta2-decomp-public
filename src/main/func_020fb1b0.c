#include "types.h"
typedef struct { u32 f0, f4, f8, fc; } D;
typedef struct { void (*cb)(u32); } Dummy;
typedef struct { u32 f0, f4, f8; void (*fc)(u32); } DD;
typedef struct { u32 f0; u8 pad[0x10]; u8 f14; u8 f15; u8 pad2[0x1a]; } E;
#define EF(f) (*(u8 *)((u8 *)&ents[i] + (f)))
#define EH (ents[i].f0)
typedef struct { u8 p[0x10]; u16 f10; u8 pad[0xa]; u8 f1c; u8 pad2[3]; } N;
extern void func_021031b8(void *);
extern u32 func_02024904(void);
extern void func_020496cc(u32, DD *);
extern void func_02024918(u32);
extern s32 func_020b5980(u32, u32);
extern s32 func_020621f8(u32);
extern void func_0206e018(u32, u8 *, u8 *);
extern u32 func_020b4e18(u32, u32);
extern s32 func_02063524(u32);
extern void func_0208158c(u32, u32, u32, DD *);
extern u8 *func_020672ec(void);
extern u32 func_02070478(void *, u32, u32, void *, u32);
extern void *data_0211e60c;
extern void *func_020427d8(u32);
extern void func_02009594(void *, u32, u32);
extern void *func_020415a0(void *, void *);
extern void func_020f1358(u32, u32);
extern s32 func_02103248(void *);
extern s32 func_0210364c(void *, u32, u32);
extern void func_020249c8(u32);
extern s32 func_02103368(void *);
extern void func_02103204(void *);
#pragma opt_strength_reduction off
s32 func_020fb1b0(E *ents, s32 count, s32 flag, DD *d, void **head)
{
    u8 st[0xf0];
    u8 b15;
    u8 b14;
    u32 ctx;
    s32 res = 0;
    s32 i;
    s32 off;
    s32 r5;
    func_021031b8(st);
    ctx = func_02024904();
    func_020496cc(ctx, d);
    func_02024918(ctx);
    i = 0;
    goto cond;
body:
    {
        r5 = 0;
        if (func_020b5980(EH, 2) != 0) r5 = 1;
        if (func_020b5980(EH, 2) == 0) {
            if (func_020621f8(EH) == 0) goto next;
        }
        func_0206e018(EH, &b15, &b14);
        if (flag == 0) {
            if (EF(0x15) == 0) goto next;
            EF(0x15) = 0;
        } else {
            EF(0x15) = (func_020b4e18(EH, 8) & 0x400) != 0;
            if (EF(0x14) != 0) EF(0x15) = 0;
            res |= EF(0x15);
        }
        if (EF(0x15) != 0) goto next;
        {
            s32 r6 = 1;
            u32 fl;
            if (EF(0x14) == 0) {
                if (func_02063524(EH) == 0) r6 = 0;
            }
            fl = (r6 ? 0x80 : 0) | (r5 ? 1 : 0);
            func_0208158c(EH, ctx, fl, d);
        }
        if ((func_020b4e18(EH, 8) & 1) == 0) goto next;
        if (r5 != 0 || EF(0x14) != 0) goto next;
        if (func_02063524(EH) != 0) goto next;
        {
            u32 id = func_02070478(func_020672ec() + 0x6c + 0xc400, 4, 0x4007, &data_0211e60c, EH) & 0xffff;
            N *n;
            if (id == 0) goto next;
            n = func_020427d8(0x20);
            func_02009594(n, 0, 0x20);
            n->f10 = id;
            n->f1c = 0;
            *head = func_020415a0(*head, n);
            func_020f1358(id, 1);
            goto w1c;
w1b:
            d->fc(1);
w1c:
            if (func_02103248(st) == 0) goto w1b;
            goto w2c;
w2b:
            d->fc(1);
w2c:
            if (func_0210364c(st, b15, b14) == 0) goto w2b;
        }
    }
next:
    i++;
cond:
    if (i < count) goto body;
    func_020249c8(ctx);
    goto w3c;
w3b:
    d->fc(1);
w3c:
    if (func_02103248(st) == 0) goto w3b;
    goto w4c;
w4b:
    d->fc(1);
w4c:
    if (func_02103368(st) != 0) goto w4b;
    func_02103204(st);
    return res;
}
