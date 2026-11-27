#include "types.h"
typedef struct {
    u8 f0, f1, f2;
    u8 pad3;
    u8 pad4;
    u8 b0 : 1;
    u8 mode : 2;
    u8 pad5 : 5;
    u8 pad6[2];
    s32 f8, fc;
} E;
typedef struct { u8 pad0; u8 f1, f2, f3; u8 d[16]; E *e[16]; } S;
typedef struct { S *s; s16 id; u16 f6; s32 f8; s8 fc; u8 fd, fe, ff; } C;
typedef struct { u8 pad[0xc]; u32 f0c; } G;
extern C *gEfxCurrentCommandContext;
extern C **gEfxCurrentSequenceContext;
extern G *gEfxCurrentInstance;
extern s32 EfxCommand_ExecuteScheduledEntry(E *, C *);

#pragma opt_lifetimes off
#pragma opt_propagation off
s32 EfxCommand_AdvancePlayback(C *c0, s32 d, s32 idx0) {
    s32 idx;
    s32 mv;
    E *e;
    s32 i;
    s32 fl;
    s32 n;
    C *c;
    c = c0;
    idx = idx0;
    gEfxCurrentCommandContext = c;
    c->f8 += d;
    n = c->s->f3;
    mv = 0;
    fl = mv;
    if (n == 0) n = 0x10;
    i = 1;
    goto c1;
b1:
    e = c->s->e[i];
    if (e == 0) goto n1;
    if (!e->b0) goto n1;
    if (e->f1 != 2) goto n1;
    if (e->fc + 1 < (c->f8 >> 12)) goto n1;
    if (e->f8 > (c->f8 >> 12)) { mv = 1; goto n1; }
    if (EfxCommand_ExecuteScheduledEntry(e, c) == 0) fl = 1;
    mv = 1;
    if (gEfxCurrentSequenceContext[idx] == 0) return 0;
n1:
    i++;
c1:
    if (i < n) goto b1;
    if (fl != 0) {
        c->f8 = c->f8 - d;
        return 1;
    }
    i = 1;
    goto c2;
b2:
    e = c->s->e[i];
    if (e == 0) goto n2;
    if (!e->b0) goto n2;
    if (e->f8 > (c->f8 >> 12)) { mv = 1; goto n2; }
    if (e->mode == 1) {
        if (!(gEfxCurrentInstance->f0c & (1 << c->fc))) goto n2;
    }
    if (e->f1 != 1) goto n2;
    if (e->f8 <= c->f6) goto n2;
    EfxCommand_ExecuteScheduledEntry(e, c);
    mv = 1;
n2:
    i++;
c2:
    if (i < n) goto b2;
    c->f6 = c->f8 >> 12;
    return mv == 0 ? 0 : (mv = 0, 1);
}
