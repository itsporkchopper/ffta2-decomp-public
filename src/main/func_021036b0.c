#include "types.h"
typedef struct { u8 pad[0xc93c]; s8 b; } G;
typedef struct N { u8 pad[0xc]; u32 id; s32 f10; s32 f14; s32 f18; u16 f1c; u16 f1e; } N;
typedef struct { u8 pad[0x100]; N *l100; void *l104; s32 pad2; s32 f10c; } S;
typedef struct { u8 pad[8]; S *s; void (*wait)(s32); } O;
extern G *func_020672ec(void);
extern void func_020a512c(s32 a);
extern s32 func_020a5178(void);
extern s32 func_020a25e8(s32 a);
extern void func_020a25c4(void);
extern s32 func_020a5268(void);
extern void func_020835a4(s32 a, s32 b, s32 c, s32 d);
extern s32 func_020836e8(s32 a, s32 b);
extern void func_020a5000(s32 a);
extern s32 func_020a4ebc(u32 a);
extern void func_020a4ed4(s32 a, s32 b);
extern s32 func_020427d8(u32 a);
extern s32 func_020a51d4(s32 a, u32 b);
extern s32 func_020a23b8(u32 a);
extern void func_0201f188(s32 a);
extern void *func_020415ec(void *l, void *e);
extern void *func_020415d8(void *l, void *e);
void func_021036b0(O *o)
{
    S *s = o->s;
    s32 r6;
    s32 r7;
    s32 r4;
    N *n;
    func_020672ec()->b++;
    func_020a512c(5);
    goto c1;
w1:
    o->wait(1);
c1:
    if (func_020a5178() == 0) goto w1;
    s->f10c = func_020a25e8(0x60);
    if (s->f10c == -1) func_020a25c4();
    func_020835a4(1, s->f10c, func_020a5268(), 0x60);
    do {
        o->wait(1);
    } while (func_020836e8(func_020a5268(), s->f10c) != 0);
    func_020a5000(3);
    func_020672ec()->b--;
top:
    n = s->l100;
    if (n != 0) {
        func_020672ec()->b++;
        r6 = func_020a4ebc((u16)n->id);
        func_020a4ed4(r6, 5);
        goto c2;
w2:
        o->wait(1);
c2:
        if (func_020a5178() == 0) goto w2;
        n->f18 = 3;
        n->f1e = 0x80;
        n->f1c = 0x20;
        r7 = func_020427d8(n->f1e);
        r4 = func_020a51d4(r7, (u16)n->id);
        n->f10 = func_020a23b8(n->f1e);
        n->f14 = s->f10c + n->f1c * r4;
        func_020835a4(0, n->f10, r7, n->f1e);
        do {
            o->wait(1);
        } while (func_020836e8(r7, n->f10) != 0);
        func_020a5000(r6);
        func_0201f188(r7);
        func_020672ec()->b--;
        s->l100 = func_020415ec(s->l100, n);
        s->l104 = func_020415d8(s->l104, n);
    }
    o->wait(1);
    goto top;
}
