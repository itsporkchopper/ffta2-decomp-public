#include "types.h"

typedef struct M { s32 type; s32 v; } M;
typedef struct Pc { u8 pad[0xb9]; u8 b9; u8 pad2; u8 bb; u8 pad3[8]; s32 b4 : 4; s32 b5 : 1; s32 b6 : 1; s32 b7 : 26; } Pc;
typedef struct T { u8 p0[4]; s16 s4; s16 s6; u16 u8; u16 ua; } T;
typedef struct O { u8 pad[0x7c]; Pc *p; } O;
typedef struct G { u8 pad0[0x38]; s32 v38; u8 pad1[0x3ee - 0x3c]; u8 f3ee; } G;
typedef struct Pair { u16 a,b; } Pair;
typedef struct H { Pair p[4]; } H;
extern G *data_ov005_02138dc0;
extern H data_ov005_02138d16;
extern T *func_020b1084(void *, s32, s32, void *);
extern void func_020b278c(void *, s32, s32, s32, s32);
extern u8 *func_020b1888(void *, s32);
extern void func_020b3790(void *, void *);
extern void func_020b2574(void *, void *);
extern void func_020b25c8(void *);
extern u32 func_0201ead8(void);
extern u32 func_020ca450(void);
extern s32 func_020e0cc0(s32);
extern u32 func_0201eae8(void);
extern u32 func_0201eac8(void);
extern void func_020b472c(void *, u32, u32, u32, u32);
extern s32 func_020b27f8(void *, s32);
extern s32 func_ov005_02136fd8(void *, void *, void *, u32);

s32 func_ov005_02137160(O *o, M *m)
{
    s32 t = m->type;
    if (t > 5) goto hi;
    if (t < 1) goto Ldef;
    switch (t) { case 1: goto L1; }
    switch (t) { case 4: goto L4; }
    switch (t) { case 5: goto L5; }
    goto Ldef;
hi:
    if (t > 13) goto Ldef;
    if (t < 12) goto Ldef;
    switch (t) { case 12: goto L12; }
    switch (t) { case 13: goto L13; }
    goto Ldef;
L1:
    {
        T *t;
        H loc;
        s32 v;
        G *g = data_ov005_02138dc0;
        v = g->v38;
        if (o == 0) {
            t = 0;
        } else {
            t = func_020b1084((u8 *)o + 0x24, v, 6, o);
        }
        func_020b278c(o, t->s4, t->s6, t->u8, t->ua);
        o->p = *(Pc **)(func_020b1888((u8 *)o + 0x24, 0x15) + 0x14);
        func_020b3790(o->p, func_ov005_02136fd8);
        if (o->p != 0) o->p->bb = 0xff;
        if (o->p != 0) o->p->b9 = 4;
        {
            s32 count=4;
            Pair *dst = loc.p;
            const Pair *src = data_ov005_02138d16.p;
            do { *dst = *src; src++; dst++; } while (--count != 0);
        }
        func_020b2574(o, &loc);
        func_020b25c8(o);
        goto Lend;
    }
L4:
        goto Lend;
L5:
        data_ov005_02138dc0->f3ee = 1;
        goto Lend;
L12:
    {
        u32 r4 = func_0201ead8();
        u32 r5 = func_020ca450();
        u32 r7;
        if (o->p->b5 && o->p->b6 && (r5 & 2)) {
            if (func_020e0cc0(0x81) == 3) r4 = 2;
        }
        r7 = func_0201eae8();
        func_020b472c(o->p, r4, r7, func_0201eac8(), r5);
        goto Lend;
    }
L13:
        if (m->v == 0x8000) goto Lend;
        if (m->v == 0x8001) {
            data_ov005_02138dc0->f3ee = 2;
        } else if (m->v == 0x8002) {
            data_ov005_02138dc0->f3ee = 2;
        }
        goto Lend;
Ldef:
        return func_020b27f8(o, 0);
Lend:
    return 0;
}
